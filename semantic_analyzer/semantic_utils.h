
/*
 * Projekt: IFJ25 Compiler
 * Soubor: semantic_utils.h
 * Autor: xkolaca00 (Adam Kolacek)
 */

#ifndef SEMANTIC_UTILS_H
#define SEMANTIC_UTILS_H

#include "stack.h"
#include "symtable.h"

ST_data* stack_search_all_scopes(scope_stack_t* stack, char* name);

#endif // SEMANTIC_UTILS_H