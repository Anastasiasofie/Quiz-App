# Quiz-App (mit C in der Konsole)

## 1. Kurzbeschreibung

Die Quiz-App ist eine Konsolenanwendung, die in C entwickelt wurde und zum Lernen und Überprüfen von Wissen dient. Nutzer können verschiedene Fragensätze zu unterschiedlichen Themen auswählen und Quizrunden mit zufällig ausgewählten Fragen spielen.

Die Fragen werden aus CSV-Dateien geladen. Dadurch können sowohl Standard-Fragensätze als auch eigene Fragensätze hinzugefügt und bestehende Themen erweitert werden. Nach jeder Quizrunde wird das Ergebnis angezeigt und gespeichert, sodass vergangene Spielergebnisse jederzeit eingesehen werden können.

## 2. Voraussetzungen

- GCC (C-Compiler)
- G++ (C++-Compiler für die Tests)
- GNU Make

## 3. Build und Start

Zum Kompilieren und Ausführen des Projekts wird eine Makefile verwendet.

Folgende Befehle stehen zur Verfügung:

| Befehl | Funktion |
| --- | --- |
| `make` | Kompiliert und startet die automatisierten Tests. |
| `make test` | Kompiliert und führt alle automatisierten Tests aus. |
| `make quiz` | Kompiliert die Quiz-Anwendung. |
| `make start` | Kompiliert die Quiz-Anwendung bei Bedarf und startet sie anschließend. |
| `make clean` | Löscht den Build-Ordner und alle darin erzeugten Dateien. |

Die erzeugten Programm- und Testdateien werden im Ordner `build/` abgelegt.

## 4. Bedienung

| Menüpunkt | Funktion |
| --- | --- |
| 1. Quiz starten | Thema wählen, Anzahl der Fragen festlegen und die Runde spielen. |
| 2. Themen anzeigen | Zeigt alle verfügbaren Themen mit der Anzahl ihrer Fragen. |
| 3. Verlauf anzeigen | Zeigt alle gespeicherten Quizergebnisse (Thema, richtige Antworten, Gesamtzahl). |
| 4. Eigene Fragen importieren | Lädt eine eigene CSV-Datei zusätzlich zu den Standardfragen. |
| 5. Beenden | Beendet das Programm. |

### Ablauf einer Quizrunde

1. Ein Thema aus der Liste auswählen (`0` führt zurück zum Menü).
2. Die gewünschte Anzahl Fragen eingeben (zwischen 1 und der Anzahl der Fragen im Thema).
3. Die Fragen werden zufällig ausgewählt und nacheinander gestellt.
4. Antworten werden mit `A`–`D` oder `1`–`4` eingegeben (Groß- und Kleinschreibung egal).
5. Mit `Q` kann die Runde abgebrochen werden. **Abgebrochene Runden werden nicht gespeichert.**
6. Nach jeder Antwort wird angezeigt, ob sie richtig war. Bei einer falschen Antwort wird die richtige Antwort genannt.
7. Am Ende erscheint das Ergebnis, das automatisch gespeichert wird.

## 5. Architektur

### 5.1 Projektstruktur

```text
Quiz-App/
├── build/              # Enthält die kompilierten Programm- und Testdateien.
├── docs/               # Enthält die CSV-Dateien mit Fragen und Spielergebnissen.
├── include/            # Enthält die Header-Dateien mit Deklarationen und Definitionen.
├── src/                # Enthält die Implementierung der Anwendung.
├── tests/              # Enthält die automatisierten Tests.
├── Makefile
└── README.md
```

### 5.2 Komponenten und ihre Aufgaben

| Komponente | Aufgabe |
| --- | --- |
| `main.c` | Steuert den Programmablauf, stellt das Hauptmenü bereit und koordiniert die Aufrufe der Komponenten. |
| `import.c` | Verantwortlich für das Einlesen und Verarbeiten der Fragensätze aus CSV-Dateien. Prüft die eingelesenen Daten auf Gültigkeit und ordnet die Fragen den entsprechenden Themen zu. |
| `quiz.c` | Implementiert die Spiellogik. Verwaltet Quizrunden, wählt Fragen zufällig aus und überprüft die Antworten der Spieler. |
| `ui.c` | Übernimmt die Darstellung von Menüs, Fragen und Ergebnissen sowie die Verarbeitung der Benutzereingaben. |
| `ergebnisse.c` | Verantwortlich für die dauerhafte Speicherung abgeschlossener Quizrunden und das Laden bereits gespeicherter Ergebnisse. |
| `data.h` | Definiert die zentralen Datenstrukturen, Konstanten und Statuscodes. |
| `quiz.h`, `import.h`, `ui.h`, `ergebnisse.h` | Enthalten die Funktionsdeklarationen der jeweiligen Komponenten. |

## 6. CSV-Format

Kopfzeile:

```text
thema;frage;antwort_a;antwort_b;antwort_c;antwort_d;richtige_antwort
```

| Index | CSV-Feld        | Struct-Zuordnung             |
|-------|-----------------|------------------------------|
| 0     | thema           | `Fragensatz.thema`           |
| 1     | frage           | `Frage.frage`                |
| 2     | antwort_a       | `Frage.antworten[0]`         |
| 3     | antwort_b       | `Frage.antworten[1]`         |
| 4     | antwort_c       | `Frage.antworten[2]`         |
| 5     | antwort_d       | `Frage.antworten[3]`         |
| 6     | richtige_antwort| `Frage.richtige_antwort`     |

### Weitere Regeln für die CSV

- **Kopfzeile:** Die erste Zeile wird immer übersprungen und muss daher die Spaltenüberschriften enthalten.
- Jede Frage muss genau 7 Felder enthalten, alle Felder müssen ausgefüllt sein.
- Die richtige Antwort wird mit `A`–`D`, `a`–`d` oder `1`–`4` angegeben.
- Leerzeilen werden ignoriert.
- Kommentarzeilen beginnen mit # am Zeilenanfang.
- Die Antworten dürfen kein Semikolon enthalten, da dieses als Trennzeichen verwendet wird.

### Technische Begrenzungen

Die Anwendung verwendet feste Größenlimits für die Speicherung der Fragen und Themen. Daraus ergeben sich folgende maximale Werte:

| Eigenschaft | Maximale Größe | Zugehörige Konstante |
| --- | ---: | --- |
| Länge von Fragen und Antworten | 255 Zeichen | `MAX_TEXT` |
| Länge eines Themennamens | 63 Zeichen | `MAX_THEMA` |
| Fragen pro Thema | 64 | `MAX_FRAGEN` |
| Anzahl der Themen | 256 | `MAX_FRAGENSATZ` |

Die Grenzwerte sind in `include/data.h` definiert.

## 7. Ergebnisse

Abgeschlossene Quizrunden werden in `docs/ergebnisse.csv` gespeichert.

Das Dateiformat lautet:

`datum;thema;richtig;gesamt`

## 8. Tests

Für die automatisierten Tests wird das C++-Testframework **Catch2** verwendet. Diese prüfen die Funktionsfähigkeit der einzelnen Komponenten sowie ausgewählte Fehlerfälle.

Format: `TEST_CASE("Beschreibung des Testfalls", "[Tag]")`

| Name | Testbereich |
| --- | --- |
| `test_import.cpp` | Laden und Verarbeiten von CSV-Fragen |
| `test_quiz.cpp` | Spiellogik und Verwaltung der Quizrunden |
| `test_ui.cpp` | Benutzereingaben und Konsolenausgabe |
| `test_ergebnisse.cpp` | Speichern und Laden von Spielergebnissen |
| `test_integration.cpp` | Zusammenspiel mehrerer Komponenten |
