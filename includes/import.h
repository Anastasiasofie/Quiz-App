#include <stdio.h>
#include "data.h"

#ifndef IMPORT_H
#define IMPORT_H

#define MAX_TEXT 256
#include "data.h"


#ifdef __cplusplus     // Damit kann man die Funktionen auch in C++ verwenden, da C++ die Namensveränderung (Name Mangling) verwendet. Mit extern "C" wird das verhindert.
extern "C" {
#endif

FILE *csv_oeffnen(const char *dateiname);

int csv_zeile_aufteilen(const char *zeile, char felder[][MAX_TEXT], int max_felder);

int csv_zeile_pruefen(int anzahl_felder);

Status felder_pruefen(char felder[][MAX_TEXT]);

int richtige_antwort_umwandeln(const char *richtige_Antwort);

Fragensatz *finde_fragensatz(Fragensammlung *sammlung, const char *thema);

Status import_csv(const char *dateiname, Fragensammlung *sammlung);

#ifdef __cplusplus
}
#endif

#endif

