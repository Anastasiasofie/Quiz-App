# Compiler
CC = gcc
CXX = g++

# Compiler-Einstellungen
CFLAGS = -Wall -Wextra -Iincludes -Isrc
CXXFLAGS = -Wall -Wextra -Iincludes -Isrc -Itests

# Build-Ordner
BUILD = build

# Alle C-Objektdateien
C_OBJECTS = $(BUILD)/quiz.o \
            $(BUILD)/import.o \
            $(BUILD)/ui.o \
            $(BUILD)/ergebnisse.o

# Alle Test-Objektdateien
TEST_OBJECTS = $(BUILD)/test_main.o \
               $(BUILD)/test_quiz.o \
               $(BUILD)/test_import.o \
               $(BUILD)/test_ui.o \
               $(BUILD)/test_ergebnisse.o \
               $(BUILD)/test_integration.o

# Diese Ziele sind Aktionen und keine Dateien
.PHONY: all test quiz start clean

# Standardziel
all: test

# Eigentliche Quiz-App erstellen
quiz: $(BUILD)/quiz.exe

$(BUILD)/quiz.exe: src/main.c $(C_OBJECTS)
	@echo "Quiz-App wird erstellt ..."
	@$(CC) $(CFLAGS) $^ -o $@

# Quiz-App starten
start: quiz
	@echo "Quiz-App wird gestartet ..."
	@./$(BUILD)/quiz.exe

# Build-Ordner erstellen
$(BUILD):
	@mkdir -p $(BUILD)

# C-Dateien kompilieren
$(BUILD)/quiz.o: src/quiz.c | $(BUILD)
	@$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/import.o: src/import.c | $(BUILD)
	@$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/ui.o: src/ui.c | $(BUILD)
	@$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/ergebnisse.o: src/ergebnisse.c | $(BUILD)
	@$(CC) $(CFLAGS) -c $< -o $@

# C++-Testdateien kompilieren
$(BUILD)/test_main.o: tests/test_main.cpp | $(BUILD)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/test_quiz.o: tests/test_quiz.cpp | $(BUILD)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/test_import.o: tests/test_import.cpp | $(BUILD)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/test_ui.o: tests/test_ui.cpp | $(BUILD)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/test_ergebnisse.o: tests/test_ergebnisse.cpp | $(BUILD)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/test_integration.o: tests/test_integration.cpp | $(BUILD)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

# Testprogramm erstellen
$(BUILD)/tests.exe: $(C_OBJECTS) $(TEST_OBJECTS)
	@echo "Testprogramm wird erstellt ..."
	@$(CXX) $^ -o $@

# Tests ausführen
test: $(BUILD)/tests.exe
	@echo "Tests werden ausgeführt ..."
	@./$(BUILD)/tests.exe

# Build-Ordner löschen
clean:
	@echo "Build-Ordner wird gelöscht ..."
	@rm -rf $(BUILD)
