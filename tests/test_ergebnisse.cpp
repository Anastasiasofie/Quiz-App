#include "catch.hpp"
#include "ergebnisse.h"

#include <cstring>
#include <cstdio>
#include <fstream>
#include <cstdlib>
#include <string>

static void testdatei_schreiben(const char *dateiname, const char *inhalt)
{
    std::ofstream datei(dateiname);
    datei << inhalt;
}

// Unit Tests für ergebnis_Zeitstempel

TEST_CASE("Zeitstempel wird korrekt erstellt", "[ergebnis_Zeitstempel]") {

    char datum[DATUM_LEN] = {};

    ergebnis_Zeitstempel(datum);

    CHECK(strlen(datum) == 16);
    CHECK(datum[4] == '-');
    CHECK(datum[7] == '-');
    CHECK(datum[10] == ' ');
    CHECK(datum[13] == ':');
}

// Unit Tests für ergebnisse_speichern

TEST_CASE("Ergebnis erfolgreich speichern", "[ergebnisse_speichern]") {

    const char *dateiname = "test_ergebnisse.csv";
    std::remove(dateiname);

    Ergebnis ergebnis = {};
    strcpy(ergebnis.datum, "2026-12-16 10:00");
    strcpy(ergebnis.thema, "Programmierung");
    ergebnis.richtig = 3;
    ergebnis.gesamt = 5;

    char meldung[MAX_MELDUNG] = {};

    CHECK(ergebnisse_speichern(dateiname, &ergebnis, meldung, sizeof(meldung)) == OK);

    std::ifstream datei(dateiname);
    REQUIRE(datei.is_open());

    std::string zeile;
    std::getline(datei, zeile);

    CHECK(zeile == "2026-12-16 10:00;Programmierung;3;5");

    datei.close();
    std::remove(dateiname);
}

TEST_CASE("Ergebnis speichern mit ungültigen Parametern","[ergebnisse_speichern]") {

    Ergebnis ergebnis = {};
    char meldung[MAX_MELDUNG] = {};

    CHECK(ergebnisse_speichern(NULL, &ergebnis,meldung, sizeof(meldung)) == ERR_PARAMETER);

    CHECK(ergebnisse_speichern("test.csv", NULL, meldung, sizeof(meldung)) == ERR_PARAMETER);

    CHECK(ergebnisse_speichern("test.csv", &ergebnis,NULL, sizeof(meldung)) == ERR_PARAMETER);

    CHECK(ergebnisse_speichern("test.csv", &ergebnis,meldung, 0) == ERR_PARAMETER);
}

// Unit Tests für ergebnisse_laden

TEST_CASE("Mehrere Ergebnisse erfolgreich laden", "[ergebnisse_laden]") {

    const char *dateiname = "test_ergebnisse.csv";

    testdatei_schreiben(dateiname, "2026-12-16 10:00;Programmierung;3;5\n" "2026-12-16 11:00;Mathematik;4;4\n");

    Ergebnis *ergebnisse = NULL;
    int anzahl = 0;
    char meldung[MAX_MELDUNG] = {};

    REQUIRE(ergebnisse_laden(dateiname, &ergebnisse, &anzahl, meldung, sizeof(meldung)) == OK);

    REQUIRE(anzahl == 2);

    CHECK(strcmp(ergebnisse[0].thema, "Programmierung") == 0);
    CHECK(ergebnisse[0].richtig == 3);
    CHECK(ergebnisse[0].gesamt == 5);

    CHECK(strcmp(ergebnisse[1].thema, "Mathematik") == 0);
    CHECK(ergebnisse[1].richtig == 4);
    CHECK(ergebnisse[1].gesamt == 4);

    free(ergebnisse);
    std::remove(dateiname);
}

TEST_CASE("Nicht vorhandene Ergebnisdatei laden", "[ergebnisse_laden]") {

    const char *dateiname = "datei_existiert_nicht.csv";
    std::remove(dateiname);

    Ergebnis *ergebnisse = NULL;
    int anzahl = 0;
    char meldung[MAX_MELDUNG] = {};

    CHECK(ergebnisse_laden(dateiname, &ergebnisse, &anzahl, meldung, sizeof(meldung)) == OK);

    CHECK(ergebnisse == NULL);
    CHECK(anzahl == 0);
}

TEST_CASE("Ungültige Ergebniszeilen werden übersprungen", "[ergebnisse_laden]") {

    const char *dateiname = "test_ergebnisse.csv";

    testdatei_schreiben(dateiname,
        "2026-12-16 10:00;Programmierung;3;5\n"
        "Das ist keine gültige Zeile\n"
        "2026-12-16 11:00;Mathematik;8;5\n"
        "2026-12-16 12:00;Informatik;2;4\n");

    Ergebnis *ergebnisse = NULL;
    int anzahl = 0;
    char meldung[MAX_MELDUNG] = {};

    REQUIRE(ergebnisse_laden(dateiname, &ergebnisse, &anzahl, meldung, sizeof(meldung)) == OK);

    REQUIRE(anzahl == 2);

    CHECK(strcmp(ergebnisse[0].thema, "Programmierung") == 0);
    CHECK(strcmp(ergebnisse[1].thema, "Informatik") == 0);

    free(ergebnisse);
    std::remove(dateiname);
}

TEST_CASE("Ergebnisse laden mit ungültigen Parametern", "[ergebnisse_laden]") {

    Ergebnis *ergebnisse = NULL;
    int anzahl = 0;
    char meldung[MAX_MELDUNG] = {};

    CHECK(ergebnisse_laden(NULL, &ergebnisse, &anzahl,meldung, sizeof(meldung)) == ERR_PARAMETER);

    CHECK(ergebnisse_laden("test.csv", NULL, &anzahl,meldung, sizeof(meldung)) == ERR_PARAMETER);

    CHECK(ergebnisse_laden("test.csv", &ergebnisse, NULL,meldung, sizeof(meldung)) == ERR_PARAMETER);

    CHECK(ergebnisse_laden("test.csv", &ergebnisse, &anzahl, NULL, sizeof(meldung)) == ERR_PARAMETER);

    CHECK(ergebnisse_laden("test.csv", &ergebnisse, &anzahl, meldung, 0) == ERR_PARAMETER);
}
