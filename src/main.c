#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ergebnisse.h"
#include "import.h"
#include "quiz.h"
#include "data.h"
#include "ui.h"

#define STANDARD_FRAGEN "data/fragen.csv"
#define STANDARD_ERGEBNISSE "data/ergebnisse.csv"


static void quiz_spielen(const Fragensatz *satz, Ergebnis *ergebnis)
{
    char themen[MAX_TEXT][MAX_THEMA];
    int anzahl_themen[MAX_THEMA];
    int n = katalog_alle_themen(satz, themen, anzahl_themen, MAX_THEMA);
    for (int i = 0; i < n; i++)
    {
        anzahl_themen[i] = katalog_anzahl_thema(satz, themen[i]);
    }

    int t = ui_wahl_thema(themen, anzahl_themen, n);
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

}
