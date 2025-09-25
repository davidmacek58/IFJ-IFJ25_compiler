.DEFAULT_GOAL := ifj

ifj: main.c scanner.c
	gcc -std=c99 -Wall -Wextra -o ifj main.c scanner.c

run: ifj
	./ifj
clean:
	rm -f ifj