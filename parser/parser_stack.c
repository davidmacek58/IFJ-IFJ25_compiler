
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: parser_stack.c
*Autori: xschorj00 (Jan Schoř),
*/

#include "parser_stack.h"
#include <stdio.h>


static bool stack_resize(stack* s) {
    if (!s) return false;

    int new_capacity = s->capacity * 2;
    void** new_items = realloc(s->items, sizeof(void*) * new_capacity);

    if (!new_items) {
        fprintf(stderr, "Error init stack.\n"); // !ERR
        return false;
    }

    s->capacity = new_capacity;
    s->items = new_items;
    
    return true;
}

stack* stack_create() {
    stack* s = malloc(sizeof(stack));
    if (!s) {
        return NULL;
    }

    s->items = malloc(sizeof(void*) * STACK_INIT_CAPACITY);

    if (!s->items) {
        free(s);
        return NULL;
    }

    s->top = -1;
    s->capacity = STACK_INIT_CAPACITY;

    return s;
}

void stack_dispose(stack* s) {
    if (!s) return;

    free(s->items);
    free(s);
}

bool stack_is_empty(stack* s) {
    if (!s) return true;
    return s->top == -1;
}

bool stack_push(stack* s, void* item) {
    if (!s) return false;
    if (s->top+1 >= s->capacity) {
        if (!stack_resize(s)) return false;
    }

    s->top++;
    s->items[s->top] = item;
    return true;
}

void* stack_pop(stack* s) {
    if (!s || stack_is_empty(s)) return NULL;

    void* item = s->items[s->top];
    s->top--;
    return item;
}

void* stack_top(stack* s) {
    if (!s || stack_is_empty(s)) return NULL;
    return s->items[s->top];
}
