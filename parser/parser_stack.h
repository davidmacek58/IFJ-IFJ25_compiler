
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: parser_stack.h
*Autori: xschorj00 (Jan Schoř),
*/


#ifndef PARSER_STACK_H
#define PARSER_STACK_H

#define STACK_INIT_CAPACITY 8

#include <stdbool.h>
#include <stdlib.h>

typedef struct stack {
    void** items;
    int top;
    int capacity;
} stack;

stack* stack_create();

void stack_dispose(stack* s);

bool stack_is_empty(stack* s);

bool stack_push(stack* s, void* item);

void* stack_pop(stack* s);

void* stack_top(stack* s);


#endif // PARSER_STACK_H
