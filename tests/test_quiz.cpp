
#include "catch.hpp"
#include "quiz.h"
#include <cstdio>
#include <cstring>

// Hilfsfunktion: Erstellt einen Fragensatz mit drei Fragen
static Fragensatz test_fragensatz()
{
    Fragensatz satz = {};
    satz.anzahl_fragen = 3;
    strcpy(satz.thema, "Programmierung");

    for (int i = 0; i < 3; i++)
    {
        snprintf(satz.fragen[i].frage, MAX_TEXT, "Frage %d", i + 1);
        satz.fragen[i].richtige_antwort = i;

        for (int j = 0; j < MAX_ANTWORTEN; j++)
        {
            snprintf(satz.fragen[i].antworten[j], MAX_TEXT, "Antwort %d", j + 1);
        }
    }

    return satz;
}

// Unit Tests für runde_starten

TEST_CASE("Quizrunde erfolgreich starten", "[runde_starten]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 2) == OK);
    REQUIRE(r.anzahl_fragen == 2);
    REQUIRE(r.aktuelle_frage == 0);
    REQUIRE(r.richtige_antworten == 0);
    REQUIRE(strcmp(r.thema, "Programmierung") == 0);
    REQUIRE(r.fragen != nullptr);

    runde_freigeben(&r);
}

TEST_CASE("Ungültige Wunschzahl ablehnen", "[runde_starten]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 0) == ERR_PARAMETER);
    REQUIRE(runde_starten(&r, &satz, "Programmierung", -1) == ERR_PARAMETER);
    REQUIRE(runde_starten(&r, &satz, "Programmierung", 4) == ERR_PARAMETER);
}

TEST_CASE("Leeren Fragensatz erkennen", "[runde_starten]")
{
    Fragensatz satz = {};
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 1) == ERR_KEINE_FRAGEN);
}

TEST_CASE("Ungültige Parameter erkennen", "[runde_starten]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(nullptr, &satz, "Programmierung", 2) == ERR_PARAMETER);
    REQUIRE(runde_starten(&r, nullptr, "Programmierung", 2) == ERR_PARAMETER);
    REQUIRE(runde_starten(&r, &satz, nullptr, 2) == ERR_PARAMETER);
}

// Unit Tests für runde_naechste

TEST_CASE("Nächste Frage erfolgreich abrufen", "[runde_naechste]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 2) == OK);

    const Frage *frage = runde_naechste(&r);

    REQUIRE(frage != nullptr);
    REQUIRE(frage == r.fragen[0]);
    REQUIRE(r.aktuelle_frage == 0);

    runde_freigeben(&r);
}

TEST_CASE("Keine Frage nach Rundenende zurückgeben", "[runde_naechste]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 1) == OK);

    REQUIRE(runde_antwort(&r, r.fragen[0]->richtige_antwort) == 1);
    REQUIRE(runde_naechste(&r) == nullptr);

    runde_freigeben(&r);
}

TEST_CASE("NULL Parameter bei nächster Frage erkennen", "[runde_naechste]")
{
    REQUIRE(runde_naechste(nullptr) == nullptr);
}

// Unit Tests für die zufällige Fragenauswahl

TEST_CASE("Nur Fragen aus dem Fragensatz auswählen", "[runde_starten]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 2) == OK);

    for (int i = 0; i < r.anzahl_fragen; i++)
    {
        bool gefunden = false;

        for (int j = 0; j < satz.anzahl_fragen; j++)
        {
            if (r.fragen[i] == &satz.fragen[j])
            {
                gefunden = true;
                break;
            }
        }

        REQUIRE(gefunden);
    }

    runde_freigeben(&r);
}

TEST_CASE("Keine Frage doppelt auswählen", "[runde_starten]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 3) == OK);

    for (int i = 0; i < r.anzahl_fragen; i++)
    {
        for (int j = i + 1; j < r.anzahl_fragen; j++)
        {
            REQUIRE(r.fragen[i] != r.fragen[j]);
        }
    }

    runde_freigeben(&r);
}

// Unit Tests für runde_antwort

TEST_CASE("Richtige Antwort erkennen", "[runde_antwort]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 1) == OK);

    int richtig = r.fragen[0]->richtige_antwort;

    REQUIRE(runde_antwort(&r, richtig) == 1);
    REQUIRE(r.richtige_antworten == 1);
    REQUIRE(r.aktuelle_frage == 1);

    runde_freigeben(&r);
}

TEST_CASE("Falsche Antwort erkennen", "[runde_antwort]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 1) == OK);

    int falsch = (r.fragen[0]->richtige_antwort + 1) % MAX_ANTWORTEN;

    REQUIRE(runde_antwort(&r, falsch) == 0);
    REQUIRE(r.richtige_antworten == 0);
    REQUIRE(r.aktuelle_frage == 1);

    runde_freigeben(&r);
}

TEST_CASE("Ungültige Antwortnummer ablehnen", "[runde_antwort]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 1) == OK);

    REQUIRE(runde_antwort(&r, -1) == -1);
    REQUIRE(runde_antwort(&r, MAX_ANTWORTEN) == -1);

    REQUIRE(r.aktuelle_frage == 0);
    REQUIRE(r.richtige_antworten == 0);

    runde_freigeben(&r);
}

TEST_CASE("Antwort nach Rundenende ablehnen", "[runde_antwort]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 1) == OK);

    int richtig = r.fragen[0]->richtige_antwort;

    REQUIRE(runde_antwort(&r, richtig) == 1);
    REQUIRE(runde_antwort(&r, richtig) == -1);

    REQUIRE(r.richtige_antworten == 1);
    REQUIRE(r.aktuelle_frage == 1);

    runde_freigeben(&r);
}

// Unit Tests für runde_beenden

TEST_CASE("Quizrunde ist am Anfang nicht beendet", "[runde_beenden]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 2) == OK);
    REQUIRE(runde_beenden(&r) == 0);

    runde_freigeben(&r);
}

TEST_CASE("Quizrunde nach letzter Antwort beenden", "[runde_beenden]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 2) == OK);

    REQUIRE(runde_antwort(&r, r.fragen[0]->richtige_antwort) == 1);
    REQUIRE(runde_beenden(&r) == 0);

    REQUIRE(runde_antwort(&r, r.fragen[1]->richtige_antwort) == 1);
    REQUIRE(runde_beenden(&r) == 1);

    runde_freigeben(&r);
}

// Unit Tests für runde_prozent

TEST_CASE("Prozentzahl korrekt berechnen", "[runde_prozent]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 2) == OK);

    int richtig = r.fragen[0]->richtige_antwort;
    int falsch = (r.fragen[1]->richtige_antwort + 1) % MAX_ANTWORTEN;

    REQUIRE(runde_antwort(&r, richtig) == 1);
    REQUIRE(runde_antwort(&r, falsch) == 0);

    REQUIRE(runde_prozent(&r) == 50.0);

    runde_freigeben(&r);
}

TEST_CASE("Null Prozent bei leerer Runde zurückgeben", "[runde_prozent]")
{
    Runde r = {};

    REQUIRE(runde_prozent(&r) == 0.0);
}

// Unit Tests für runde_freigeben

TEST_CASE("Quizrunde erfolgreich freigeben", "[runde_freigeben]")
{
    Fragensatz satz = test_fragensatz();
    Runde r = {};

    REQUIRE(runde_starten(&r, &satz, "Programmierung", 2) == OK);

    runde_freigeben(&r);

    REQUIRE(r.fragen == nullptr);
    REQUIRE(r.anzahl_fragen == 0);
    REQUIRE(r.aktuelle_frage == 0);
    REQUIRE(r.richtige_antworten == 0);
}
