.DEFAULT_GOAL := ifj

ifj: main.c scanner.c symtable.c
	gcc -std=c99 -Wall -Wextra -o ifj main.c scanner.c symtable.c

run: ifj
	./ifj
clean:
	rm -f ifj