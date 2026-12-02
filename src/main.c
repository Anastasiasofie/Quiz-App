#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ergebnisse.h"
#include "import.h"
#include "quiz.h"
#include "data.h"
#include "ui.h"

#define STANDARD_FRAGEN "docs/fragen.csv"
#define STANDARD_ERGEBNISSE "docs/ergebnisse.csv"   //Docs statt data


/*static void quiz_spielen(const Fragensatz *satz, Ergebnis *ergebnis)
{
    char themen[MAX_TEXT][MAX_THEMA];
    int anzahl_themen[MAX_THEMA];
    int n = katalog_alle_themen(satz, themen, anzahl_themen, MAX_THEMA); //katalog_alle_themen nicht definiert
    for (int i = 0; i < n; i++)
    {
        anzahl_themen[i] = katalog_anzahl_thema(satz, themen[i]);  //katalog_anzahl_thema nicht definiert
    }

    int t = ui_wahl_thema(themen, anzahl_themen, n); //heißt ui_themen_wahl
    if (t < 0)
        return;

    char promt[64];
    int wunsch;
    snprintf(promt, sizeof promt, "Wie viele Fragen (1-%d)?", anzahl_themen[t]);
    if (ui_lese_zahl(promt, 1, anzahl_themen[t], &wunsch))
        return;

        Runde r;
        Status s = runde_starten(&r, satz, themen[t], wunsch);
        if (s != OK)
        {
            ui_fehler("Die Quizrunde konnte nicht gestartet werden.");
            return;
        }

    while (!runde_beendet(&r))
    {
        const Frage *frage = runde_naechste(&r);
        int antwort = ui_frage_stellen(frage, r.aktuelle_frage + 1, r.anzahl_fragen);
        if (antwort < 0)
            {
                runde_freigeben(&r);
                return;
            }
            int ok = runde_antworten(&r, antwort);
            ui_rueckmeldung(ok, frage);
    }

    ui_ergebnis_anzeigen(&r);

    Ergebnis ergebnis_aktuell;
    memset(&ergebnis_aktuell, 0, sizeof ergebnis_aktuell);
    ergebnis_Zeitstempel(ergebnis_aktuell.datum);
    snprintf(ergebnis_aktuell.thema, sizeof ergebnis_aktuell.thema, "%s", r.thema);

    ergebnis_aktuell.richtig = r.richtige_antworten;
    ergebnis_aktuell.gesamt = r.anzahl_fragen;

    char meldung[MAX_MELDUNG];
    if (ergebnisse_speichern(STANDARD_ERGEBNISSE, &ergebnis_aktuell, meldung, sizeof meldung) != OK)
    {
        ui_fehler(meldung);
    }
    runde_freigeben(&r);
}*/

static void quiz_spielen(const Fragensatz *satz)
{
    if (satz == NULL || satz->anzahl_fragen <= 0) {
        ui_fehler("Keine Fragen für dieses Thema vorhanden.");
        return;
    }

    int wunsch;
    char prompt[64];

    snprintf(prompt, sizeof prompt,"Wie viele Fragen (1-%d)?",satz->anzahl_fragen);

    if (!ui_lesen_zahl(prompt, 1, satz->anzahl_fragen, &wunsch))
        return;

    Runde r;

    Status s = runde_starten(&r, satz, satz->thema, wunsch);

    if (s != OK) {
        ui_fehler("Die Quizrunde konnte nicht gestartet werden.");
        return;
    }

    // Fragen durchlaufen
    while (!runde_beenden(&r))
    {
        const Frage *frage = runde_naechste(&r);

        int antwort = ui_frage_stellen(frage,r.aktuelle_frage + 1,r.anzahl_fragen);

        if (antwort < 0) {
            runde_freigeben(&r);
            return;
        }

        int richtig = runde_antwort(&r, antwort);

        ui_rueckmeldung(richtig, frage);
    }

    // Ergebnis anzeigen
    ui_ergebnis(r.richtige_antworten, r.anzahl_fragen);

    // Ergebnis vorbereiten
    Ergebnis neu;
    memset(&neu, 0, sizeof neu);

    ergebnis_Zeitstempel(neu.datum);

    snprintf(neu.thema, sizeof neu.thema,
             "%s", r.thema);

    neu.richtig = r.richtige_antworten;
    neu.gesamt = r.anzahl_fragen;

    // Ergebnis dauerhaft speichern
    char meldung[MAX_MELDUNG];

    if (ergebnisse_speichern(STANDARD_ERGEBNISSE,&neu,meldung,sizeof meldung) != OK)
    {
        ui_fehler(meldung);
    }
    else {
    ui_info("Ergebnis wurde dauerhaft gespeichert.");
    }

    runde_freigeben(&r);
}



static void verlauf_zeigen(const char *erg_pfad){
    Ergebnis *liste;
    int n;
    char meldung[MAX_MELDUNG];
    if (ergebnisse_laden(erg_pfad, &liste, &n, meldung, sizeof meldung) != OK)
    {
        ui_fehler(meldung);
        return;
    }
    ui_verlauf_anzeigen(liste, n);
    free(liste);
}


int main(int argc, char **argv)
{  

    (void)argc;
    (void)argv;
     int wahl;
    
     static Fragensammlung sammlung = {0};

   if (import_csv(STANDARD_FRAGEN, &sammlung) != OK) {
    ui_fehler("Fragen konnten nicht importiert werden.");
    return 1;
}

    // Hauptmenü
    do
    {
        wahl = ui_hauptmenue();

        switch (wahl)
        {
            case 1:
            {
                // Thema auswählen
                int t = ui_themen_wahl(&sammlung);

                if (t >= 0 &&
                    t < sammlung.anzahl_fragensaetze)
                {
                    quiz_spielen(&sammlung.saetze[t]);
                }

                break;
            }

            case 2:
                // Alle Themen anzeigen
                ui_themen_anzeigen(&sammlung);
                break;

            case 3:
                // Gespeicherten Verlauf anzeigen
                verlauf_zeigen(STANDARD_ERGEBNISSE);
                break;

            case 4:
                // Programm beenden
                ui_info("Quiz-App wird beendet.");
                break;

            default:
                ui_fehler("Ungültige Menüauswahl.");
                break;
        }

    } while (wahl != 4);

    return 0;
}