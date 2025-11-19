
# variables
.DEFAULT_GOAL := ifj
.PHONY: run clean

# compiler and flags
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
CFLAGS += -g
# CFLAGS += -I
CFLAGS += -Iparser
CFLAGS += -Iscanner
CFLAGS += -Isymtable
# new from xkolaca00
CFLAGS += -Isemantic_analyzer
CFLAGS += -Igenerator
CFLAGS += -Iinstruction_table
CFLAGS += -Iprint_manager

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
OBJS += $(BUILD_DIR)/parser_stack.o
OBJS += $(BUILD_DIR)/expression_parser.o

# new from xkolaca00
OBJS += $(BUILD_DIR)/semantic_analyzer.o
OBJS += $(BUILD_DIR)/semantic_checks.o
OBJS += $(BUILD_DIR)/ast_ext.o
OBJS += $(BUILD_DIR)/ast_builder_ext.o
OBJS += $(BUILD_DIR)/generator.o
OBJS += $(BUILD_DIR)/instruction_table.o
OBJS += $(BUILD_DIR)/print_manager.o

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

$(BUILD_DIR)/parser.o: parser/parser.c parser/parser.h parser/ast.h scanner/scanner.h parser/expression_parser.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/ast.o: parser/ast.c parser/ast.h scanner/scanner.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/parser_stack.o: parser/parser_stack.c parser/parser_stack.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/expression_parser.o: parser/expression_parser.c parser/expression_parser.h parser/parser.h parser/ast.h parser/parser_stack.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

#new from xkolaca00
$(BUILD_DIR)/semantic_analyzer.o: semantic_analyzer/semantic_analyzer.c semantic_analyzer/semantic_analyzer.h semantic_analyzer/semantic_checks.h semantic_analyzer/semantic_errors.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/semantic_checks.o: semantic_analyzer/semantic_checks.c semantic_analyzer/semantic_checks.h semantic_analyzer/semantic_errors.h semantic_analyzer/semantic_analyzer.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/ast_ext.o: semantic_analyzer/ast_ext.c semantic_analyzer/ast_ext.h parser/ast.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/ast_builder_ext.o: semantic_analyzer/ast_builder_ext.c semantic_analyzer/ast_builder_ext.h parser/ast.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/generator.o: generator/generator.c generator/generator.h generator/generator.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
	
$(BUILD_DIR)/instruction_table.o: generator/instruction_table.c generator/instruction_table.h generator/generator.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
	
$(BUILD_DIR)/print_manager.o: generator/print_manager.c generator/print_manager.h generator/generator.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
	
pack:
	cp -r symtable/* odevzdani
	cp -r semantic_analyzer/* odevzdani
	cp -r scanner/* odevzdani
	cp -r parser/* odevzdani
	cp -r generator/* odevzdani
	cp rozsireni odevzdani
	cp rozdeleni odevzdani
	cp dokumentace.pdf odevzdani
	cp main.c odevzdani
	rm odevzdani/README.md
	rm odevzdani/scanner_tests.c
	rm odevzdani/symtable_tests.c

# tests
# zkusil jsem přepsat i ty testy, co jsi tam Davide měl, ale nemám to jak otestovat
TEST_TARGET = scanner_tests
TEST_OBJS = $(BUILD_DIR)/scanner_tests.o $(BUILD_DIR)/scanner.o $(BUILD_DIR)/symtable.o

SYMTABLE_TEST_TARGET = symtable_tests
SYMTABLE_TEST_OBJS = $(BUILD_DIR)/symtable_tests.o $(BUILD_DIR)/symtable.o $(BUILD_DIR)/stack.o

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

run_symtable_tests: $(SYMTABLE_TEST_TARGET)
	./$(SYMTABLE_TEST_TARGET)


# clean
clean:
	rm -f $(TARGET) $(TEST_TARGET)
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET) $(SYMTABLE_TEST_TARGET)
	rm -f odevzdani/*.c
	rm -f odevzdani/*.h
	rm -f odevzdani/*.o
	rm -f odevzdani/rozdeleni
	rm -f odevzdani/rozsireni
	rm -f odevzdani/*pdf

zip: 
	rm -f *.zip
	make clean
	make pack
	cd odevzdani && zip -r ../xmacekd00.zip .
	make clean


# pro nefanoušky makefile je zde tutorial jak přidat další položku
# mezi .o files je potřeba přidat daný .o soubor stejným způsobem, jako tam jsou ty předchozí
# mezi .o build je potřeba přidat i build pro daný .o (opět stejně), je tam potřeba vložit všechny závislosti
# !! pokud byla založená nová složka, je potřeba ji přidat nahorů k CFLAGS jako -Islozka
