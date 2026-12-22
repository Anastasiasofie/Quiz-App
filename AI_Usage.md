# Einsatz von KI Werkzeugen

## 1. Verwendete KI Werkzeuge

Claude (Anthropic)
ChatGPT (Open AI)

Wir haben beide Werkzeuge als begleitende Hilfsmittel eingesetzt. Die Aufgabenstellung war vorgegeben. Die Wahl der Programmiersprache (C), die Struktur und die ausgearbeiteten Anforderungen stammen von uns.

## 2. Einsatzbereiche

Verständnis, Fehlerbehebung, Code generierung, Instruktionshilfe, Formulierungshilfe, Erstellung von Hilfsfunktionen

## 3. Konkrete Beispiele

### Verständnis

Erläuterung von zu verwendenden Funktionen und Erklärhilfe für undurchsichtigen Code Stellen.

### Fehlerbehebung

KI wurde gefragt warum ein Fehler auftritt und wie man ihn behebt. KI hat erklärt warum bestimmte Funktionen nicht funktionieren wie sie sollten.

### Code generierung

Bei Unklarheit über Vorgehen, wurde KI nach einem Lösungsvorschlag gebeten. Dieses Code fragment wurde überprüft mit dem aktuellen Wissensstand und nach der Überprüfung gegebenenfalls übernommen.

Make file : überwiegend von KI geschrieben, von uns überprüft

### Instruktionshilfe

Hilfestellung beim Vorgehen : Manche Teile der Aufgabenstellung waren nicht direkt einsichtig. KI wurde benutzt um Vorgehen zu zeigen.

Beispielsituation : Am Anfang des Projekts wurde KI gefragt wie man den import iplementieren kann. KI hat mehrere Möglichkeiten ausgegeben. Darunter auch die Verwendung von structs. Es wurde sich dann unabhängig davon mit den Möglichkeiten beschäftigt und selber abgewägt was für uns eine gute möglichkeit wäre.

### Formulierungshilfe

Anforderungsdokumentation sprachlich aufbereitet und ausführlicher ausformuliert. Es wurde keine User Storys vollständig mittels generativer KI erzeugt.
AI_Usage und Readme mittels KI sprachlich überprüft

### Hilfsfunktionen

Fragenkatalog wurden vollständig mittels Generativer KI erzeugt und ungeprüft in eine CSV Datei gespeichert.

## 4. Überprüfung der Ergebnisse

Eigenständiges Nachvollziehen der Codes :
Wenn Code generiert wurde, wurde er IMMER durchgelesen und nachvollzogen. Erst wenn alles verständlich war, wurde er teilweise übernommen. Es wurden immer nur Teile übernommen und nie ganze Files.

Team Reviews :
Durch die Pull Requests und ähnliches haben wir gegenseitetig überprüft was der andere schreibt und ob das Sinn macht.

Unit Tests die selber geschrieben wurden :
Durch die Verwendung von Catch2 konnten Unit tests leicht geschrieben werden. Dadurch konnte man dann überprüfen ob der von KI generierte Code mit dem Rest zusammenpasst und die gewünschte Ausgabe erzeugt.

Code wurde ausgeführt und es wurden gezielt Fehlerfälle angeschaut :
Der Code wurde oft auch ausgeführt und es wurden gezielt falsche Angaben gemacht um zu schauen wie es sich verhält.

## 5. Zusammenfassung

KI wurde als begleitendes Tool benutzt. Überwiegend zum Verständnis, Fehlerbehebung und Code Erweiterung.
