//Hier wird getestet ob die einzelnen Module zusammenarbeiten können
#include "catch.hpp"

#include "data.h"
#include "import.h"
#include "ui.h"
#include "quiz.h"
#include "ergebnisse.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <unistd.h>

// Simuliert Benutzereingaben und fängt printf-Ausgaben ab
class ConsoleTest {
private:
    FILE* eingabe;
    FILE* ausgabe;
    int alte_stdin;
    int alte_stdout;

public:
    ConsoleTest(const char* benutzereingabe = "") {
        eingabe = tmpfile();
        ausgabe = tmpfile();

        fputs(benutzereingabe, eingabe);
        rewind(eingabe);

        fflush(stdout);

        alte_stdin = dup(fileno(stdin));
        alte_stdout = dup(fileno(stdout));

        dup2(fileno(eingabe), fileno(stdin));
        dup2(fileno(ausgabe), fileno(stdout));

        clearerr(stdin);
        clearerr(stdout);
    }

    std::string output() {
        fflush(stdout);
        rewind(ausgabe);

        char puffer[4096];
        std::string text;

        size_t gelesen;
        while ((gelesen = fread(puffer, 1, sizeof(puffer), ausgabe)) > 0) {
            text.append(puffer, gelesen);
        }

        return text;
    }

    ~ConsoleTest() {
        fflush(stdout);

        dup2(alte_stdin, fileno(stdin));
        dup2(alte_stdout, fileno(stdout));

        close(alte_stdin);
        close(alte_stdout);

        fclose(eingabe);
        fclose(ausgabe);

        clearerr(stdin);
        clearerr(stdout);
    }
};

// Integrationstest: Import + UI

TEST_CASE("Importierte Fragen funktionieren mit der UI", "[import][ui][integration]") {

    static Fragensammlung sammlung = {};

    // 1. CSV importieren
    std::memset(&sammlung, 0, sizeof(sammlung));

    REQUIRE(import_csv("docs/fragen.csv", &sammlung) == OK);

    REQUIRE(sammlung.anzahl_fragensaetze == 2);


    // 2. Themenanzeige testen
    {
        ConsoleTest console;

        ui_themen_anzeigen(&sammlung);

        std::string text = console.output();

        CHECK(text.find("Allgemeinwissen") != std::string::npos);
        CHECK(text.find("C-Programmierung") != std::string::npos);
    }


    // 3. Thema auswählen (Eingabe: 1)
    int thema_index;

    {
        ConsoleTest console("1\n");

        thema_index = ui_themen_wahl(&sammlung);

        std::string text = console.output();

        CHECK(text.find("Allgemeinwissen") != std::string::npos);
    }

    REQUIRE(thema_index == 0);


    // 4. Erste Frage beantworten (Eingabe: B)
    Fragensatz* satz = &sammlung.saetze[thema_index];

    REQUIRE(satz->anzahl_fragen > 0);

    Frage* frage = &satz->fragen[0];

    int antwort;

    {
        ConsoleTest console("B\n");

        antwort = ui_frage_stellen(frage, 1, satz->anzahl_fragen);

        std::string text = console.output();

        CHECK(text.find("Was ist die Hauptstadt von Australien?")!= std::string::npos);

        CHECK(text.find("Canberra") != std::string::npos);
    }

    CHECK(antwort == 1);


    // 5. Rückmeldung testen
    {
        ConsoleTest console;

        int richtig = (antwort == frage->richtige_antwort);

        ui_rueckmeldung(richtig, frage);

        std::string text = console.output();

        CHECK(text.find("Richtig!") != std::string::npos);
    }
}

//Integrationstest: Import + Quizlogik 

TEST_CASE("Importierte Fragen können für eine Quizrunde verwendet werden","[integration][import][quiz]") {

    // 1. Fragen importieren
   static Fragensammlung sammlung = {};

    REQUIRE(import_csv("docs/fragen.csv", &sammlung) == OK);
    REQUIRE(sammlung.anzahl_fragensaetze > 0);

    // 2. Ersten Fragensatz auswählen
    Fragensatz *satz = &sammlung.saetze[0];

    REQUIRE(satz->anzahl_fragen > 0);

    // 3. Quizrunde mit importierten Fragen starten
    Runde runde = {};

    REQUIRE(runde_starten(&runde, satz, satz->thema, 1) == OK);

    CHECK(runde.anzahl_fragen == 1);
    CHECK(runde.thema == std::string(satz->thema));

    // 4. Prüfen, ob eine importierte Frage verwendet wird
    const Frage *frage = runde_naechste(&runde);

    REQUIRE(frage != nullptr);

    bool gefunden = false;

    for (int i = 0; i < satz->anzahl_fragen; i++) {
        if (frage == &satz->fragen[i]) {
            gefunden = true;
            break;
        }
    }

    CHECK(gefunden);

    // 5. Antwort auswerten
    int antwort = frage->richtige_antwort;

    CHECK(runde_antwort(&runde, antwort) == 1);
    CHECK(runde.richtige_antworten == 1);
    CHECK(runde_beenden(&runde));

    // 6. Speicher freigeben
    runde_freigeben(&runde);
}

//Integrationstest: Quizlogik + Ergebnisse
// Integrationstest: Quizlogik + Ergebnisspeicherung

TEST_CASE("Quizergebnis kann nach einer Runde gespeichert werden","[integration][quiz][ergebnisse]") {

    // 1. Test-Fragensatz erstellen
    Fragensatz satz = {};
    strcpy(satz.thema, "Programmierung");

    satz.anzahl_fragen = 1;
    strcpy(satz.fragen[0].frage, "Was ist C?");
    satz.fragen[0].richtige_antwort = 1;

    // 2. Quizrunde starten
    Runde runde = {};

    REQUIRE(runde_starten(&runde, &satz, satz.thema, 1) == OK);

    // 3. Richtige Antwort geben
    CHECK(runde_antwort(&runde, 1) == 1);

    // 4. Ergebnis aus den Rundendaten erstellen
    Ergebnis ergebnis = {};

    strcpy(ergebnis.datum, "2026-12-16 10:00");
    strcpy(ergebnis.thema, runde.thema);

    ergebnis.richtig = runde.richtige_antworten;
    ergebnis.gesamt = runde.anzahl_fragen;

    // 5. Ergebnis speichern
    const char* dateiname = "test_integration_ergebnis.csv";
    std::remove(dateiname);

    char meldung[MAX_MELDUNG] = {};

    REQUIRE(ergebnisse_speichern(dateiname, &ergebnis, meldung, sizeof(meldung) ) == OK);

    // 6. Gespeicherte Datei überprüfen
    FILE* datei = fopen(dateiname, "r");
    REQUIRE(datei != NULL);

    char zeile[512] = {};

    REQUIRE(fgets(zeile, sizeof(zeile), datei) != NULL);

    CHECK(strcmp(zeile,"2026-12-16 10:00;Programmierung;1;1\n") == 0);

    fclose(datei);

    // 7. Aufräumen
    runde_freigeben(&runde);
    std::remove(dateiname);
}