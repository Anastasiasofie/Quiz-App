#include "catch.hpp"
#include "import.h"

#include <string.h>
#include <fstream>
#include <cstdio>
#include <cstdlib>

// Unit Tests für csv_oeffnen

TEST_CASE("CSV Datei erfolgreich öffnen", "[csv_oeffnen]")
{

    FILE *datei = csv_oeffnen("docs/fragen.csv");

    CHECK(datei != NULL);

    if (datei != NULL)
    {
        fclose(datei);
    }
}

TEST_CASE("Nicht existierende CSV Datei öffnen", "[csv_oeffnen]")
{

    FILE *datei = csv_oeffnen("docs/datei_existiert_nicht.csv");

    CHECK(datei == NULL);
}

// Unit Tests für csv_zeile_aufteilen

TEST_CASE("CSV Zeile korrekt aufteilen [csv_zeile_aufteilen]")
{

    char felder[4][MAX_TEXT];

    int anzahl = csv_zeile_aufteilen(
        "Wie heisst du?;Max;Mueller;20",
        felder,
        4);

    CHECK(anzahl == 4);

    CHECK(strcmp(felder[0], "Wie heisst du?") == 0);
    CHECK(strcmp(felder[1], "Max") == 0);
    CHECK(strcmp(felder[2], "Mueller") == 0);
    CHECK(strcmp(felder[3], "20") == 0);
}

TEST_CASE("CSV Zeile mit nur einem Feld", "[csv_zeile_aufteilen]")
{

    char felder[4][MAX_TEXT];

    int anzahl = csv_zeile_aufteilen("Hallo", felder, 4);

    CHECK(anzahl == 1);
    CHECK(strcmp(felder[0], "Hallo") == 0);
}

TEST_CASE("CSV Zeile mit leeren Feldern", "[csv_zeile_aufteilen]")
{

    char felder[4][MAX_TEXT];

    int anzahl = csv_zeile_aufteilen("Max;;20;", felder, 4);

    CHECK(anzahl == 4);

    CHECK(strcmp(felder[0], "Max") == 0);
    CHECK(strcmp(felder[1], "") == 0);
    CHECK(strcmp(felder[2], "20") == 0);
    CHECK(strcmp(felder[3], "") == 0);
}

TEST_CASE("NULL als Zeile", "[csv_zeile_aufteilen]")
{

    char felder[4][MAX_TEXT];

    CHECK(csv_zeile_aufteilen(NULL, felder, 4) == -1);
}

TEST_CASE("NULL als Feldmatrix", "[csv_zeile_aufteilen]")
{

    CHECK(csv_zeile_aufteilen("Max;20", NULL, 4) == -1);
}

TEST_CASE("Maximale Feldanzahl gleich null", "[csv_zeile_aufteilen]")
{

    char felder[4][MAX_TEXT];

    CHECK(csv_zeile_aufteilen("Max;20", felder, 0) == -1);
}

TEST_CASE("Mehr Felder als erlaubt", "[csv_zeile_aufteilen]")
{

    char felder[2][MAX_TEXT];

    CHECK(csv_zeile_aufteilen("Max;20;Berlin", felder, 2) == -1);
}

TEST_CASE("Text ist zu lang", "[csv_zeile_aufteilen]")
{

    char zeile[300];

    memset(zeile, 'A', 300);

    char felder[2][MAX_TEXT];

    CHECK(csv_zeile_aufteilen(zeile, felder, 2) == -1);
}

// Unit Tests für csv_zeile_pruefen

TEST_CASE("csv_zeile_pruefen prüft die Anzahl der Felder", "[csv_zeile_pruefen]")
{

    SECTION("Genau sieben Felder")
    {
        CHECK(csv_zeile_pruefen(7) == 1);
    }

    SECTION("Zu wenige Felder")
    {
        CHECK(csv_zeile_pruefen(6) == 0);
        CHECK(csv_zeile_pruefen(0) == 0);
    }

    SECTION("Zu viele Felder")
    {
        CHECK(csv_zeile_pruefen(8) == 0);
    }
}

// Unit Tests für felder_pruefen

TEST_CASE("felder_pruefen prüft die Pflichtfelder", "[felder_pruefen]")
{

    char felder[7][MAX_TEXT] = {
        "Thema",
        "Frage",
        "Antwort A",
        "Antwort B",
        "Antwort C",
        "Antwort D",
        "A"};

    SECTION("Alle Pflichtfelder sind ausgefüllt")
    {
        CHECK(felder_pruefen(felder) == OK);
    }

    SECTION("Thema fehlt")
    {
        strcpy(felder[0], "");
        CHECK(felder_pruefen(felder) == ERR_UNGUELTIGES_THEMA);
    }

    SECTION("Frage fehlt")
    {
        strcpy(felder[1], "");
        CHECK(felder_pruefen(felder) == ERR_UNGUELTIGE_FRAGE);
    }

    SECTION("Antwort A fehlt")
    {
        strcpy(felder[2], "");
        CHECK(felder_pruefen(felder) == ERR_UNGUELTIGE_ANTWORT);
    }

    SECTION("Antwort B fehlt")
    {
        strcpy(felder[3], "");
        CHECK(felder_pruefen(felder) == ERR_UNGUELTIGE_ANTWORT);
    }

    SECTION("Antwort C fehlt")
    {
        strcpy(felder[4], "");
        CHECK(felder_pruefen(felder) == ERR_UNGUELTIGE_ANTWORT);
    }

    SECTION("Antwort D fehlt")
    {
        strcpy(felder[5], "");
        CHECK(felder_pruefen(felder) == ERR_UNGUELTIGE_ANTWORT);
    }

    SECTION("Null-Zeiger wird übergeben")
    {
        CHECK(felder_pruefen(nullptr) == ERR_PARAMETER);
    }
}

// Unit Tests für richtige_antwort_umwandeln

TEST_CASE("richtige_antwort_umwandeln wandelt Antworten korrekt um", "[richtige_antwort_umwandeln]")
{

    SECTION("Großbuchstaben A bis D")
    {
        CHECK(richtige_antwort_umwandeln("A") == 0);
        CHECK(richtige_antwort_umwandeln("B") == 1);
        CHECK(richtige_antwort_umwandeln("C") == 2);
        CHECK(richtige_antwort_umwandeln("D") == 3);
    }

    SECTION("Kleinbuchstaben a bis d")
    {
        CHECK(richtige_antwort_umwandeln("a") == 0);
        CHECK(richtige_antwort_umwandeln("b") == 1);
        CHECK(richtige_antwort_umwandeln("c") == 2);
        CHECK(richtige_antwort_umwandeln("d") == 3);
    }

    SECTION("Zahlen 1 bis 4")
    {
        CHECK(richtige_antwort_umwandeln("1") == 0);
        CHECK(richtige_antwort_umwandeln("2") == 1);
        CHECK(richtige_antwort_umwandeln("3") == 2);
        CHECK(richtige_antwort_umwandeln("4") == 3);
    }

    SECTION("Ungültige Eingaben")
    {
        CHECK(richtige_antwort_umwandeln("E") == -1);
        CHECK(richtige_antwort_umwandeln("5") == -1);
        CHECK(richtige_antwort_umwandeln("") == -1);
        CHECK(richtige_antwort_umwandeln("AB") == -1);
        CHECK(richtige_antwort_umwandeln(NULL) == -1);
    }
}

// Unit tests für finde_fragensatz

TEST_CASE("Vorhandenes Thema finden", "[finde_fragensatz]")
{

    static Fragensammlung sammlung = {};
    // wurde mit static deklariert, da sonst stack overflow -> dynamische Speicherallokierung muss noch implementiert werden

    sammlung.anzahl_fragensaetze = 2;

    strcpy(sammlung.saetze[0].thema, "Mathematik");
    strcpy(sammlung.saetze[1].thema, "Informatik");

    Fragensatz *ergebnis = finde_fragensatz(&sammlung, "Informatik");

    REQUIRE(ergebnis != NULL);
    CHECK(strcmp(ergebnis->thema, "Informatik") == 0);
}

TEST_CASE("finde_fragensatz gibt NULL zurück, wenn Thema nicht existiert", "[finde_fragensatz]")
{

    static Fragensammlung sammlung = {};

    sammlung.anzahl_fragensaetze = 2;

    strcpy(sammlung.saetze[0].thema, "Mathematik");
    strcpy(sammlung.saetze[1].thema, "Informatik");

    Fragensatz *ergebnis =
        finde_fragensatz(&sammlung, "Physik");

    REQUIRE(ergebnis == NULL);
}

TEST_CASE("finde_fragensatz gibt NULL bei leerer Sammlung zurück", "[finde_fragensatz]")
{

    static Fragensammlung sammlung = {};

    sammlung.anzahl_fragensaetze = 0;

    Fragensatz *ergebnis =
        finde_fragensatz(&sammlung, "Mathematik");

    REQUIRE(ergebnis == NULL);
}

TEST_CASE("finde_fragensatz gibt den richtigen Fragensatz zurück", "[finde_fragensatz]")
{

    static Fragensammlung sammlung = {};

    sammlung.anzahl_fragensaetze = 3;

    strcpy(sammlung.saetze[0].thema, "Mathematik");
    strcpy(sammlung.saetze[1].thema, "Informatik");
    strcpy(sammlung.saetze[2].thema, "Biologie");

    Fragensatz *ergebnis =
        finde_fragensatz(&sammlung, "Biologie");

    REQUIRE(ergebnis == &sammlung.saetze[2]);
    REQUIRE(strcmp(ergebnis->thema, "Biologie") == 0);
}

// Integrationstest für import_csv

// Test 1: Erfolgreicher Import mit mehreren Themen
TEST_CASE("CSV-Datei wird korrekt importiert und erweitert", "[import_csv]")
{

    const char *dateiname = "docs/fragen.csv";

    Fragensammlung *sammlung = (Fragensammlung *)calloc(1, sizeof(Fragensammlung));

    REQUIRE(sammlung != NULL);

    // 1. Standardfragen importieren
    REQUIRE(import_csv(dateiname, sammlung) == OK);

    // Zwei Themen müssen vorhanden sein
    REQUIRE(sammlung->anzahl_fragensaetze == 2);

    // Erstes Thema überprüfen
    Fragensatz *allgemeinwissen = finde_fragensatz(sammlung, "Allgemeinwissen");

    REQUIRE(allgemeinwissen != NULL);
    REQUIRE(allgemeinwissen->anzahl_fragen == 8);

    CHECK(strcmp(allgemeinwissen->fragen[0].antworten[1], "Canberra") == 0);
    CHECK(allgemeinwissen->fragen[0].richtige_antwort == 1);

    // Zweites Thema überprüfen
    Fragensatz *programmieren = finde_fragensatz(sammlung, "C-Programmierung");

    REQUIRE(programmieren != NULL);
    REQUIRE(programmieren->anzahl_fragen == 8);
    CHECK(programmieren->fragen[0].richtige_antwort == 2);

    // 2. Eigene CSV-Datei erstellen
    const char *eigene_datei = "test_eigene_fragen.csv";

    {
        std::ofstream datei(eigene_datei);

        datei << "Thema;Frage;Antwort A;Antwort B;Antwort C;Antwort D;Richtige Antwort\n";
        datei << "Allgemeinwissen;Wie viele Beine hat eine Spinne?;6;8;10;12;B\n";
        datei << "Weltraum;Welcher Planet ist der Sonne am naechsten?;Venus;Mars;Merkur;Jupiter;C\n";
    }

    // 3. Eigene Fragen zusätzlich importieren
    REQUIRE(import_csv(eigene_datei, sammlung) == OK);

    // 4. Prüfen, ob die bestehende Frageanzahl erhöht wurde
    CHECK(allgemeinwissen->anzahl_fragen == 9);

    // 5. Prüfen, ob ein neues Thema angelegt wurde
    CHECK(sammlung->anzahl_fragensaetze == 3);

    Fragensatz *weltraum = finde_fragensatz(sammlung, "Weltraum");

    REQUIRE(weltraum != NULL);
    CHECK(weltraum->anzahl_fragen == 1);

    // Aufräumen
    free(sammlung);
    std::remove(eigene_datei);
}

// Test 2: Fehlende Datei erkennen
TEST_CASE("Fehlende CSV-Datei wird erkannt", "[import_csv]")
{

    Fragensammlung *sammlung =
        (Fragensammlung *)calloc(1, sizeof(Fragensammlung));

    REQUIRE(sammlung != NULL);

    REQUIRE(import_csv("datei_existiert_nicht.csv", sammlung) == ERR_DATEI_FEHLT);

    free(sammlung);
}

// Test 3: Fehlerhafte CSV-Datei erkennen
TEST_CASE("Fehlerhafte CSV-Zeile wird erkannt", "[import_csv]")
{

    const char *dateiname = "test_fehler.csv";

    {
        std::ofstream datei(dateiname);

        datei << "thema;frage;antwort_a;antwort_b;antwort_c;antwort_d;richtig\n";

        // Es fehlt ein Feld
        datei << "Allgemeinwissen;Hauptstadt?;Bonn;Berlin;Hamburg;Muenchen\n";
    }

    Fragensammlung *sammlung =
        (Fragensammlung *)calloc(1, sizeof(Fragensammlung));

    REQUIRE(sammlung != NULL);

    REQUIRE(import_csv(dateiname, sammlung) == ERR_FORMAT);

    free(sammlung);
    std::remove(dateiname);
}

// Test 4: Ungültige richtige Antwort erkennen
TEST_CASE("Ungültige richtige Antwort wird erkannt", "[import_csv]")
{

    const char *dateiname = "test_antwort.csv";

    {
        std::ofstream datei(dateiname);

        datei << "thema;frage;antwort_a;antwort_b;antwort_c;antwort_d;richtig\n";
        datei << "Allgemeinwissen;Hauptstadt?;Bonn;Berlin;Hamburg;Muenchen;E\n";
    }

    Fragensammlung *sammlung =
        (Fragensammlung *)calloc(1, sizeof(Fragensammlung));

    REQUIRE(sammlung != NULL);

    REQUIRE(import_csv(dateiname, sammlung) == ERR_UNGUELTIGE_ANTWORT);

    free(sammlung);
    std::remove(dateiname);
}

// Test 5: Kopfzeile, Kommentare, Leerzeilen und Windows-Zeilenenden
TEST_CASE("CSV ignoriert Kopfzeile Kommentare und Leerzeilen", "[import_csv]")
{

    const char *dateiname = "test_format.csv";

    {
        std::ofstream datei(dateiname, std::ios::binary);

        datei << "thema;frage;antwort_a;antwort_b;antwort_c;antwort_d;richtig\r\n";
        datei << "\r\n";
        datei << "# Kommentarzeile\r\n";
        datei << "Allgemeinwissen;Hauptstadt?;Bonn;Berlin;Hamburg;Muenchen;B\r\n";
    }

    Fragensammlung *sammlung =
        (Fragensammlung *)calloc(1, sizeof(Fragensammlung));

    REQUIRE(sammlung != NULL);

    REQUIRE(import_csv(dateiname, sammlung) == OK);

    REQUIRE(sammlung->anzahl_fragensaetze == 1);
    REQUIRE(sammlung->saetze[0].anzahl_fragen == 1);

    REQUIRE(sammlung->saetze[0].fragen[0].richtige_antwort == 1);

    free(sammlung);
    std::remove(dateiname);
}

// Test 6: Leere CSV-Datei erkennen
TEST_CASE("Leere CSV-Datei wird erkannt", "[import_csv]")
{

    const char *dateiname = "test_leer.csv";

    // Eine leere CSV-Datei erstellen
    {
        std::ofstream datei(dateiname);
    }

    Fragensammlung *sammlung =
        (Fragensammlung *)calloc(1, sizeof(Fragensammlung));

    REQUIRE(sammlung != NULL);

    // Import muss ERR_DATEI_LEER zurückgeben
    REQUIRE(import_csv(dateiname, sammlung) == ERR_DATEI_LEER);

    // Aufräumen
    free(sammlung);
    std::remove(dateiname);
}