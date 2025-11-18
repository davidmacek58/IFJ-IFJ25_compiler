
/*
 * Projekt: Prekladac jazyka IFJ25
 * Soubor: semantic_checks.h
 * Autori: xkolaca00 (Adam Koláček),
 */



#ifndef SEMANTIC_CHECKS_H
#define SEMANTIC_CHECKS_H

#include "semantic_errors.h"
#include "symtable.h"
#include "stack.h"
#include "ast.h"
#include <stdbool.h>


typedef struct {
    data_type type;
    bool is_null;
} typeinfo_t;


typedef struct {
    scope_stack_t scopes;
    ST_data* current_function;
    ST_data* current_class;
} semantic_context_t;


void semantic_context_init(semantic_context_t* ctx);
void semantic_context_dispose(semantic_context_t* ctx);

semantic_error_t check_statement(semantic_context_t* ctx, ast_statement_node* sta);
semantic_error_t check_expression(semantic_context_t* ctx, ast_node* exp, typeinfo_t* out_type);


#endif // SEMANTIC_CHECKS_H
