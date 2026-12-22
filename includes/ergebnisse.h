// Ergebnisse dauerhaft speichern

#ifndef ERGEBNISSE_H
#define ERGEBNISSE_H

#include <stdio.h>
#include "data.h"

#ifdef __cplusplus
extern "C"
{
#endif

    // Hängt ein Ergbenis an eine CSV Datei an, gibt 0 bei Fehler zurück, sonst 1
    Status ergebnisse_speichern(const char *dateiname, const Ergebnis *ergebnis);

    // Lädt alle gespeicherten ERgebnisse aus einer CSV Datei, gibt 0 bei Fehler zurück, sonst 1
    Status ergebnisse_laden(const char *dateiname, Ergebnis **ergebnisse, int *anzahl_ergebnisse);

    // Trägt akzuelle Datum & Uhrzeit ein
    void ergebnis_Zeitstempel(char datum[DATUM_LEN]);

#ifdef __cplusplus
}
#endif

#endif
