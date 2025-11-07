
# variables
.DEFAULT_GOAL := ifj
.PHONY: run clean

# compiler and flags
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
# CFLAGS += -I
CFLAGS += -Iparser
CFLAGS += -Iscanner
CFLAGS += -Isymtable

# boild dir (for .o files)
BUILD_DIR = build

TARGET = ifj

# .o files
OBJS = $(BUILD_DIR)/main.o
OBJS += $(BUILD_DIR)/scanner.o
OBJS += $(BUILD_DIR)/parser.o
OBJS += $(BUILD_DIR)/ast.o
OBJS += $(BUILD_DIR)/symtable.o
OBJS += $(BUILD_DIR)/stack.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)


# run rule
run: $(TARGET)
	./$(TARGET)

# make build directorz if does not exist
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)


# build all the .o files
$(BUILD_DIR)/main.o: main.c parser/parser.h parser/ast.h scanner/scanner.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/scanner.o: scanner/scanner.c scanner/scanner.h scanner/token.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/symtable.o: symtable/symtable.c symtable/symtable.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/stack.o: symtable/stack.c symtable/stack.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/parser.o: parser/parser.c parser/parser.h parser/ast.h scanner/scanner.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/ast.o: parser/ast.c parser/ast.h scanner/scanner.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@


# tests
# zkusil jsem přepsat i ty testy, co jsi tam Davide měl, ale nemám to jak otestovat
TEST_TARGET = scanner_tests
TEST_OBJS = $(BUILD_DIR)/scanner_tests.o $(BUILD_DIR)/scanner.o $(BUILD_DIR)/symtable.o

SYMTABLE_TEST_TARGET = symtable_tests
SYMTABLE_TEST_OBJS = $(BUILD_DIR)/symtable_tests.o \
					 $(BUILD_DIR)/symtable.o\
					 $(BUILD_DIR)/stack.o

$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $(TEST_TARGET) $(TEST_OBJS)

$(BUILD_DIR)/scanner_tests.o: scanner/scanner_tests.c scanner/scanner.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run_scanner_tests: $(TEST_TARGET)
	./$(TEST_TARGET)

$(SYMTABLE_TEST_TARGET): $(SYMTABLE_TEST_OBJS)
	$(CC) $(CFLAGS) -o $(SYMTABLE_TEST_TARGET) $(SYMTABLE_TEST_OBJS)

$(BUILD_DIR)/symtable_tests.o: symtable/symtable_tests.c symtable/symtable.h symtable/stack.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/stack.o: symtable/stack.c symtable/stack.h symtable/symtable.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run_symtable_tests: $(SYMTABLE_TEST_TARGET)
	./$(SYMTABLE_TEST_TARGET)


# clean
clean:
	rm -f $(TARGET) $(TEST_TARGET)
	rm -rf $(BUILD_DIR)


# pro nefanoušky makefile je zde tutorial jak přidat další položku
# mezi .o files je potřeba přidat daný .o soubor stejným způsobem, jako tam jsou ty předchozí
# mezi .o build je potřeba přidat i build pro daný .o (opět stejně), je tam potřeba vložit všechny závislosti
# !! pokud byla založená nová složka, je potřeba ji přidat nahorů k CFLAGS jako -Islozka


# old \
.DEFAULT_GOAL := ifj \
\
.PHONY: run clean \
\
CFLAGS = -std=c99 -Wall -Wextra \
ifj: main.o scanner.o symtable.o parser.o ast.o \
	gcc $(CFLAGS) -o ifj main.o scanner.o symtable.o parser.o ast.o \
\
main.o: main.c scanner.h token.h parser.h ast.h \
	gcc $(CFLAGS) -c main.c -o main.o \
\
scanner.o: scanner.c scanner.h token.h \
	gcc $(CFLAGS) -c scanner.c -o scanner.o \
\
symtable.o: symtable.c token.h \
	gcc $(CFLAGS) -c symtable.c -o symtable.o \
\
parser.o: parser.c parser.h ast.h scanner.h token.h \
	gcc $(CFLAGS) -c parser.c -o parser.o \
\
ast.o: ast.c ast.h scanner.h token.h \
	gcc $(CFLAGS) -c ast.c -o ast.o \
\
run: ifj \
	./ifj \
clean: \
	rm -f scanner_tests \
	rm -f ifj \
	rm -f *.o \
\
scanner_tests: scanner_tests.o scanner.o symtable.o \
	gcc $(CFLAGS) -o scanner_tests scanner_tests.o scanner.o symtable.o \
\
scanner_tests.o: scanner_tests.c scanner.h symtable.c token.h \
	gcc $(CFLAGS) -c scanner_tests.c -o scanner_tests.o \
\
run_scanner_tests: scanner_tests \
	./scanner_tests