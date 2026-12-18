//Wird von allen  Modulen verwendet

#ifndef DATA_H
#define DATA_H

#define MAX_TEXT 256    //Länge Fragen / Antworttext
#define MAX_FRAGEN 64   //Länge Fragen / Antworttext
#define MAX_THEMA 64    //Länge eines Themennamens
#define MAX_MELDUNG 256 //Länge einer fehlermeldung
#define MAX_FRAGENSATZ 256
#define MAX_ANTWORTEN 4 //Antwortmöglichkeiten pro Frage
#define DATUM_LEN 20    //JJJJ-MM-TT HH:MM

typedef enum {
    OK = 0,
    ERR_DATEI_FEHLT,     //Datei existiert nicht
    ERR_DATEI_LEER,     //Datei enthält keine Frage
    ERR_DATEI_LESEN,    //Datei konnte nicht gelesen werden
    ERR_SPEICHER,       //malloc, realloc fehlerhaft
    ERR_SCHREIBEN,      //Datei konnte nicht geschrieben werden
    ERR_PARAMETER,      //ungültiger Funktionsaufruf
    ERR_ZEILE_ZU_LANG,  //Zeile in CSV Datei zu lang
    ERR_UNGUELTIGE_FRAGE, //Ungültige Frage in CSV Datei
    ERR_UNGUELTIGES_THEMA,  //Ungültiges Thema in CSV Datei
    ERR_UNGUELTIGE_ANTWORT,  //Ungültige richtige Antwort in CSV Datei
    ERR_FORMAT,          //Ungültiges Format in CSV Datei
    ERR_MAX_THEMEN,      //Maximale Anzahl an Themen erreicht
    ERR_MAX_FRAGEN,      //Maximale Anzahl an Fragen erreicht
    ERR_KEINE_FRAGEN,     // Ausgewähltes Thema enthält keine Fragen
}Status;


//Structs für die Fragen und Fragensätze

typedef struct {

    char frage[MAX_TEXT];

    char antworten[MAX_ANTWORTEN][MAX_TEXT];

    int richtige_antwort;

} Frage;


typedef struct {
    
    Frage fragen[MAX_FRAGEN];

    char thema[MAX_TEXT];

    int anzahl_fragen;

    int kapazitaet;   //vielleicht überflüssig

    int uebersprungen;

    char erste_warnung[MAX_MELDUNG];

} Fragensatz;

typedef struct {

    Fragensatz saetze[MAX_FRAGENSATZ];

    int anzahl_fragensaetze;

} Fragensammlung;


typedef struct {

    char datum[DATUM_LEN];

    char thema[MAX_TEXT];

    int richtig;

    int gesamt;

} Ergebnis;


#endif
