/*
 * Project: IFJ25 Compiler
 * File: semantic_utils.h
 * Author: xkolaca00 (Adam Kolacek)
 */

#ifndef SEMANTIC_UTILS_H
#define SEMANTIC_UTILS_H

#include "stack.h"
#include "symtable.h"

ST_data* stack_search_all_scopes(scope_stack_t* stack, char* name);

static char* generate_func_key(const char* name, int param_count) {
    // If it's a built-in function (Ifj.*), do not mangle it, or
    // ensure consistency with init_builtins.
    // For IFJ25, only user functions are overloaded.
    if (strncmp(name, "Ifj.", 4) == 0) {
        // Return built-in functions as they are
        char* key = malloc(strlen(name) + 1);
        strcpy(key, name);
        return key;
    }

    // For user functions: "name$count"
    int len = strlen(name) + 20; // + buffer for the number
    char* key = malloc(len);
    sprintf(key, "%s$%d", name, param_count);
    return key;
}

#endif // SEMANTIC_UTILS_H