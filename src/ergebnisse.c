#include "ergebnisse.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Ergebnisse dauerhaft speichern
void ergebnis_Zeitstempel(char datum[DATUM_LEN])
{
    time_t jetzt = time(NULL);
    struct tm *zeitinfo = localtime(&jetzt);

    if (!zeitinfo || strftime(datum, DATUM_LEN, "%Y-%m-%d %H:%M", zeitinfo) == 0)
    {
        strcpy(datum, "Unbekannt");
    }
}

// Hängt ein Ergebnis an eine CSV Datei an, gibt 0 bei Fehler zurück, sonst 1
Status ergebnisse_speichern(const char *dateiname, const Ergebnis *ergebnis)
{

    if (!dateiname || !ergebnis)
    {
        return ERR_PARAMETER;
    }

    FILE *datei = fopen(dateiname, "a");
    if (!datei)
    {
        return ERR_SCHREIBEN;
    }

    int geschrieben = fprintf(datei, "%s;%s;%d;%d\n", ergebnis->datum, ergebnis->thema, ergebnis->richtig, ergebnis->gesamt);
    if (fclose(datei) != 0 || geschrieben < 0)
    {
        return ERR_SCHREIBEN;
    }

    return OK;
}

Status ergebnisse_laden(const char *dateiname, Ergebnis **ergebnisse, int *anzahl_ergebnisse)
{
    if (!dateiname || !ergebnisse || !anzahl_ergebnisse)
    {
        return ERR_PARAMETER;
    }

    *ergebnisse = NULL;
    *anzahl_ergebnisse = 0;

    FILE *datei = fopen(dateiname, "r");

    if (!datei)
    {
        if (errno == ENOENT)
        {
            return OK;
        }

        return ERR_DATEI_LESEN;
    }

    int kap = 0;
    Ergebnis *liste = NULL;
    char zeile[512];

    while (fgets(zeile, sizeof(zeile), datei))
    {
        Ergebnis ergebnis;
        if (sscanf(zeile, "%19[^;];%63[^;];%d;%d", ergebnis.datum, ergebnis.thema, &ergebnis.richtig, &ergebnis.gesamt) != 4)
        {
            continue;
        }
        if (ergebnis.gesamt <= 0 || ergebnis.richtig < 0 || ergebnis.richtig > ergebnis.gesamt)
            continue;

        if (*anzahl_ergebnisse >= kap)
        {
            int neu = kap ? kap * 2 : 16;
            Ergebnis *neu_liste = realloc(liste, neu * sizeof(Ergebnis));
            if (!neu_liste)
            {
                free(liste);
                fclose(datei);
                *anzahl_ergebnisse = 0;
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
