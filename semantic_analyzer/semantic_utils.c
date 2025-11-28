
/*
 * Projekt: IFJ25 Compiler
 * Soubor: semantic_utils.c
 * Autor: xkolaca00 (Adam Kolacek)
 */

#include "semantic_utils.h"
#include <stddef.h>

ST_data* stack_search_all_scopes(scope_stack_t* stack, char* name) {
    if (!stack || stack->top < 0) return NULL;

    for (int i = stack->top; i >= 0; i--) {
        symtable_t current_scope = stack->items[i];
        
        ST_data* found = symtable_search(current_scope, name);
        if (found) {
            return found;
        }
    }

    return NULL;
}