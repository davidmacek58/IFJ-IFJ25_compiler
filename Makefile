
.DEFAULT_GOAL := ifj

.PHONY: run clean 

CFLAGS = -std=c99 -Wall -Wextra



ifj: main.o scanner.o symtable.o
	gcc $(CFLAGS) -o ifj main.o scanner.o symtable.o

main.o: main.c scanner.h token.h
	gcc $(CFLAGS) -c main.c -o main.o

scanner.o: scanner.c scanner.h token.h
	gcc $(CFLAGS) -c scanner.c -o scanner.o

symtable.o: symtable.c token.h
	gcc $(CFLAGS) -c symtable.c -o symtable.o

run: ifj
	./ifj
clean:
	rm -f scanner_tests
	rm -f ifj
	rm -f *.o

scanner_tests: scanner_tests.o scanner.o symtable.o
	gcc $(CFLAGS) -o scanner_tests scanner_tests.o scanner.o symtable.o

scanner_tests.o: scanner_tests.c scanner.h symtable.c token.h
	gcc $(CFLAGS) -c scanner_tests.c -o scanner_tests.o

run_scanner_tests: scanner_tests
	./scanner_tests