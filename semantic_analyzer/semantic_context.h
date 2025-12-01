/*
 * Projekt: IFJ25 Compiler
 * Soubor: semantic_context.h
 * Autor: xkolaca00 (Adam Kolacek)
 */

#ifndef SEMANTIC_CONTEXT_H
#define SEMANTIC_CONTEXT_H

#include "symtable.h"
#include "stack.h"
#include <stdbool.h>

typedef struct {
    symtable_t global_tab;       
    scope_stack_t local_stack;
    
    bool inside_loop;            
    const char* current_func_name; 
    
} semantic_context_t;

#endif // SEMANTIC_CONTEXT_H