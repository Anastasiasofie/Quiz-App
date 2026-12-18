#include "ergebnisse.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


void ergebnis_Zeitstempel(char datum[DATUM_LEN]) {
    time_t jetzt = time(NULL);
    struct tm *zeitinfo = localtime(&jetzt);

    if (!zeitinfo || strftime(datum, DATUM_LEN, "%Y-%m-%d %H:%M", zeitinfo) == 0){
        strcpy(datum, "Unbekannt");
    }
}

Status ergebnisse_speichern(const char *dateiname, const Ergebnis *ergebnis, char *meldung, size_t meldung_anzahl) {
    
    if (!dateiname || !ergebnis || !meldung || meldung_anzahl == 0) {
        return ERR_PARAMETER;
    }

    meldung[0] = '\0';

    FILE *datei = fopen(dateiname, "a");
    if (!datei) {
        snprintf(meldung, meldung_anzahl, "Fehler beim Öffnen der Datei: %s", strerror(errno));
        return ERR_SCHREIBEN;
    }

    int geschrieben = fprintf(datei, "%s;%s;%d;%d\n", ergebnis->datum, ergebnis->thema, ergebnis->richtig, ergebnis->gesamt);
    if (fclose(datei) != 0 || geschrieben < 0) {
        snprintf(meldung, meldung_anzahl, "Schreiben in '%s' ist fehlgeschlagen", dateiname);
        return ERR_SCHREIBEN;
    }

    return OK;
}

Status ergebnisse_laden(const char *dateiname, Ergebnis **ergebnisse, int *anzahl_ergebnisse, char *meldung, size_t meldung_anzahl)
{
    if (!dateiname || !ergebnisse || !anzahl_ergebnisse || !meldung || meldung_anzahl == 0){
        return ERR_PARAMETER;
    }

    meldung[0] = '\0';
    *ergebnisse = NULL;
    *anzahl_ergebnisse = 0;

    FILE *datei = fopen(dateiname, "r");
    if (!datei) {
        if (errno == ENOENT)
            return OK;
        snprintf(meldung, meldung_anzahl, "Ergebnissdatei '%s' ist nicht Lesbar (%s)", dateiname, strerror(errno));
        return ERR_DATEI_FEHLT;
    }

    int kap = 0;
    Ergebnis *liste = NULL;
    char zeile[512];

    while(fgets(zeile, sizeof(zeile), datei)) {
        Ergebnis ergebnis;
        if (sscanf(zeile, "%19[^;];%63[^;];%d;%d", ergebnis.datum, ergebnis.thema, &ergebnis.richtig, &ergebnis.gesamt) != 4) {
            continue;
        }
        if (ergebnis.gesamt <= 0 || ergebnis.richtig < 0 || ergebnis.richtig > ergebnis.gesamt)
            continue;

        if (*anzahl_ergebnisse >= kap)
        {
            int neu = kap ? kap * 2 : 16;
            Ergebnis *neu_liste = realloc(liste, neu * sizeof(Ergebnis));
            if (!neu_liste) {
                free(liste);
                fclose(datei);
                *anzahl_ergebnisse = 0;
                snprintf(meldung, meldung_anzahl, "Nicht genug Speicher");
                return ERR_SPEICHER;
            }
            liste = neu_liste;
            kap = neu;
        }
        liste[(*anzahl_ergebnisse)++] = ergebnis;
    }
    fclose(datei);
    *ergebnisse = liste;
    return OK;
}
