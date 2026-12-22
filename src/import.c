#include "import.h"
#include "daten.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE *csv_oeffnen(const char *dateiname)
{ // öffnet CSV Datei und gibt FILE Zeiger zurück, bei Fehler gibt es NULL zurück
    FILE *datei = fopen(dateiname, "r");

    if (datei == NULL)
    {
        return NULL;
    }

    return datei;
}

int csv_zeile_aufteilen(const char *zeile, char felder[][MAX_TEXT], int max_felder)
{
    //felder ist eine Matrix, jede Zeile ist ein char array,Frage, antwort_a und so weiter wird da drin gespeichert

    if (zeile == NULL || felder == NULL || max_felder <= 0)
    {
        return -1;
    }

    int feld = 0;
    int position = 0;

    for (int i = 0;; i++)
    {

        char zeichen = zeile[i];

        // definierte Trennzeichen
        if (zeichen == ';' || zeichen == '\0' || zeichen == '\n' || zeichen == '\r')
        {
        // Prüfen ob die maximale Anzahl an Feldern überschritten ist
            if (feld >= max_felder)
            {
                return -1;
            }

            felder[feld][position] = '\0';

            feld++;
            position = 0;

            if (zeichen == '\0' || zeichen == '\n' || zeichen == '\r')
            {
                break;
            }
        }
        else
        {

            if (feld >= max_felder || position >= MAX_TEXT - 1)
            {
                return -1;
            }

            felder[feld][position] = zeichen;
            position++;
        }
    }

    return feld; // Anzahl der gefunden Felder wird zurückgegeben
}

int csv_zeile_pruefen(int anzahl_felder)
{
    if (anzahl_felder != 7)
    {
        return 0;
    }

    return 1;
}

Status felder_pruefen(char felder[][MAX_TEXT])
{
    if (felder == NULL)
    {
        return ERR_PARAMETER;
    }

    // Thema prüfen
    if (strlen(felder[0]) == 0)
    {
        return ERR_UNGUELTIGES_THEMA;
    }

    // Frage prüfen
    if (strlen(felder[1]) == 0)
    {
        return ERR_UNGUELTIGE_FRAGE;
    }

    // Antwortmöglichkeiten prüfen
    for (int i = 2; i <= 5; i++)
    {
        if (strlen(felder[i]) == 0)
        {
            return ERR_UNGUELTIGE_ANTWORT;
        }
    }

    // Ob die richtige Antwort gültig ist, wird später in der Funktion import_csv überprüft

    return OK;
}

// wichtig damit man als Antwort sowohl 1-4 als auch A-D eingeben kann
int richtige_antwort_umwandeln(const char *richtige_antwort)
{

    if (richtige_antwort == NULL || strlen(richtige_antwort) != 1)
    {
        return -1;
    }

    char zeichen = richtige_antwort[0];

    if (zeichen >= 'a' && zeichen <= 'd')
    {
        zeichen = zeichen - 'a' + 'A';
    }

    if (zeichen >= 'A' && zeichen <= 'D')
    {
        return zeichen - 'A';
    }

    if (zeichen >= '1' && zeichen <= '4')
    {
        return zeichen - '1';
    }

    return -1;
}

Fragensatz *finde_fragensatz(Fragensammlung *sammlung, const char *thema)
{

    if (sammlung == NULL || thema == NULL)
    {
        return NULL;
    }

    if (sammlung->anzahl_fragensaetze < 0 ||
        sammlung->anzahl_fragensaetze > MAX_FRAGENSATZ)
    {
        return NULL;
    }

    for (int i = 0; i < sammlung->anzahl_fragensaetze; i++)
    {

        if (strcmp(sammlung->saetze[i].thema, thema) == 0)
        {
            return &sammlung->saetze[i];
        }
    }

    return NULL;
}

Status import_csv(const char *dateiname, Fragensammlung *sammlung)
{

    if (dateiname == NULL || sammlung == NULL)
    {
        return ERR_PARAMETER;
    }

    FILE *datei = csv_oeffnen(dateiname);

    if (datei == NULL)
    {
        return ERR_DATEI_FEHLT;
    }

    // Maximale Länge einer Zeile:
    // 7 Felder mit jeweils maximal MAX_TEXT - 1 Zeichen,
    // 6 Trennzeichen und ein Zeilenende.

    char zeile[7 * MAX_TEXT + 2];

    char felder[7][MAX_TEXT];

    int zeilennummer = 0;

    int importierte_fragen = 0;

    while (fgets(zeile, sizeof(zeile), datei) != NULL)
    {

        zeilennummer++;

        // Kopfzeile überspringen
        if (zeilennummer == 1)
        {
            continue;
        }

        // Leerzeilen ignorieren
        if (zeile[0] == '\n' || zeile[0] == '\r')
        {
            continue;
        }

        // Kommentarzeilen ignorieren
        if (zeile[0] == '#')
        {
            continue;
        }

        // Prüfen, ob die Zeile vollständig eingelesen wurde
        if (strchr(zeile, '\n') == NULL && !feof(datei))
        {
            fclose(datei);
            return ERR_ZEILE_ZU_LANG;
        }

        // CSV-Zeile aufteilen
        int anzahl_felder = csv_zeile_aufteilen(zeile, felder, 7);

        // Prüfen, ob die Zeile zu lang oder fehlerhaft ist
        if (anzahl_felder == -1)
        {
            fclose(datei);
            return ERR_FORMAT;
        }

        // Anzahl der Felder prüfen
        if (!csv_zeile_pruefen(anzahl_felder))
        {
            fclose(datei);
            return ERR_FORMAT;
        }

        // Inhalte der einzelnen Felder prüfen
        Status status = felder_pruefen(felder);

        if (status != OK)
        {
            fclose(datei);
            return status;
        }

        // Richtige Antwort überprüfen
        int richtige_antwort = richtige_antwort_umwandeln(felder[6]);

        if (richtige_antwort == -1)
        {
            fclose(datei);
            return ERR_UNGUELTIGE_ANTWORT;
        }

        // Passenden Fragensatz suchen
        Fragensatz *satz = finde_fragensatz(sammlung, felder[0]);

        // Thema existiert noch nicht
        if (satz == NULL)
        {

            if (sammlung->anzahl_fragensaetze >= MAX_FRAGENSATZ)
            {
                fclose(datei);
                return ERR_MAX_THEMEN;
            }

            satz = &sammlung->saetze[sammlung->anzahl_fragensaetze];

            memset(satz, 0, sizeof(Fragensatz));

            strcpy(satz->thema, felder[0]);

            sammlung->anzahl_fragensaetze++;
        }

        // Prüfen, ob im Fragensatz noch Platz ist
        if (satz->anzahl_fragen >= MAX_FRAGEN)
        {
            fclose(datei);
            return ERR_MAX_FRAGEN;
        }

        // Neue Frage anlegen
        Frage *frage = &satz->fragen[satz->anzahl_fragen];

        strcpy(frage->frage, felder[1]);

        for (int i = 0; i < 4; i++)
        {
            strcpy(frage->antworten[i], felder[i + 2]);
        }

        frage->richtige_antwort = richtige_antwort;

        satz->anzahl_fragen++;
        importierte_fragen++;
    }

    fclose(datei);

    if (importierte_fragen == 0)
    {
        return ERR_DATEI_LEER;
    }

    return OK;
}
