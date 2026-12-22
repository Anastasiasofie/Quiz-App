#ifndef QUIZ_H
#define QUIZ_H

#include "daten.h"
#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct
    {
        char thema[MAX_THEMA];
        const Frage **fragen;
        int anzahl_fragen;
        int aktuelle_frage;
        int richtige_antworten;
    } Runde;

    // Ungültige Wunschzahl (<= 0 oder > verfügbare Fragen) ergibt ERR_PARAMETER
    Status runde_starten(Runde *r, const Fragensatz *k, const char *thema, int wunsch);

    // Nächste Frage oder NULL, wenn Runde beendet ist
    const Frage *runde_naechste(const Runde *r);

    int runde_antwort(Runde *r, int auswahl);

    int runde_beenden(const Runde *r);

    double runde_prozent(const Runde *r);

    void runde_freigeben(Runde *r);
#ifdef __cplusplus
}
#endif

#endif
