#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ergebnisse.h"
#include "import.h"
#include "quiz.h"
#include "daten.h"
#include "ui.h"

// Standard-Dateipfade für Fragen und Ergebnisse
#define STANDARD_FRAGEN "docs/fragen.csv"
#define STANDARD_ERGEBNISSE "docs/ergebnisse.csv"

static void quiz_spielen(const Fragensatz *satz)
{
    if (satz == NULL)
    {
        ui_fehler("Es konnte kein Thema zum Spielen ausgewählt werden.");
        return;
    }

    if (satz->anzahl_fragen <= 0)
    {
        ui_status_fehler(ERR_KEINE_FRAGEN);
        return;
    }

    int wunsch;
    char prompt[64];

    snprintf(prompt, sizeof prompt, "Wie viele Fragen (1-%d)?", satz->anzahl_fragen);

    if (!ui_lesen_zahl(prompt, 1, satz->anzahl_fragen, &wunsch))
        return;

    Runde r;

    Status s = runde_starten(&r, satz, satz->thema, wunsch);

    if (s != OK)
    {
        ui_status_fehler(s);
        return;
    }

    // Fragen durchlaufen
    while (!runde_beenden(&r))
    {
        const Frage *frage = runde_naechste(&r);

        int antwort = ui_frage_stellen(frage, r.aktuelle_frage + 1, r.anzahl_fragen);

        if (antwort < 0)
        {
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
    Status status = ergebnisse_speichern(STANDARD_ERGEBNISSE, &neu);

    if (status != OK)
    {
        ui_status_fehler(status);
    }
    else
    {
        ui_info("Ergebnis wurde dauerhaft gespeichert.");
    }

    runde_freigeben(&r);
}

static void verlauf_zeigen(const char *erg_pfad)
{
    Ergebnis *liste;
    int n;
    Status status = ergebnisse_laden(erg_pfad, &liste, &n);

    if (status != OK)
    {
        ui_status_fehler(status);
        return;
    }
    ui_verlauf_anzeigen(liste, n);
    free(liste);
}

static int standard_fragen_laden(Fragensammlung *sammlung)
{
    Status status = import_csv(STANDARD_FRAGEN, sammlung);

    if (status != OK)
    {
        ui_status_fehler(status);
        return 0;
    }

    return 1;
}

// Funktion zum Importieren eigener Fragen
static void eigene_fragen_importieren(Fragensammlung *sammlung)
{
    char dateiname[MAX_TEXT];

    printf("\n====================================\n");
    printf("        EIGENE FRAGEN IMPORTIEREN\n");
    printf("====================================\n\n");

    printf("Pfad zur eigenen CSV-Datei: ");

    if (!ui_lese_zeile(dateiname, sizeof(dateiname)))
    {
        ui_fehler("Dateipfad konnte nicht gelesen werden.");
        return;
    }

    if (dateiname[0] == '\0')
    {
        ui_fehler("Kein Dateipfad angegeben.");
        return;
    }

    Status status = import_csv(dateiname, sammlung);

    if (status != OK)
    {
        ui_status_fehler(status);
        return;
    }

    ui_info("Eigene Fragen wurden erfolgreich hinzugefuegt.");
}

int main(int argc, char **argv)
{

    (void)argc;
    (void)argv;
    int wahl;

    static Fragensammlung sammlung = {0};
    int fragen_geladen = 0;

    // Hauptmenü
    do
    {
        wahl = ui_hauptmenue();

        if (wahl == -1)
        {
            break;
        }

        switch (wahl)
        {
        case 1:
        {
            if (!fragen_geladen)
            {
                if (!standard_fragen_laden(&sammlung))
                {
                    break;
                }
                fragen_geladen = 1;
            }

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
            if (!fragen_geladen)
            {
                if (!standard_fragen_laden(&sammlung))
                {
                    break;
                }
                fragen_geladen = 1;
            }

            // Alle Themen anzeigen
            ui_themen_anzeigen(&sammlung);
            break;
        case 3:
            // Gespeicherten Verlauf anzeigen
            verlauf_zeigen(STANDARD_ERGEBNISSE);
            break;
        case 4:
            if (!fragen_geladen)
            {
                if (!standard_fragen_laden(&sammlung))
                {
                    break;
                }
                fragen_geladen = 1;
            }

            eigene_fragen_importieren(&sammlung);
            break;

        case 5:
            // Programm beenden
            ui_info("Quiz-App wird beendet.");
            break;

        default:
            ui_fehler("Ungültige Menüauswahl.");
            break;
        }

    } while (wahl != 5);

    return 0;
}
