
/*
 * Projekt: Prekladac jazyka IFJ25
 * Soubor: semantic_checks.h
 * Autori: xkolaca00 (Adam Koláček),
 */


#ifndef SEMANTIC_CHECKS_H
#define SEMANTIC_CHECKS_H

#include "symtable.h"
#include "ast.h"
#include "stack.h"
#include "semantic_errors.h"

struct semantic_context_t;

typedef struct { 
    data_type type; 
    bool is_null; 
} typeinfo_t;


void semantic_context_init(struct semantic_context_t* ctx);
void semantic_context_dispose(struct semantic_context_t* ctx);

semantic_error_t check_statement(struct semantic_context_t* ctx, ast_statement_node* sta);
semantic_error_t check_expression(struct semantic_context_t* ctx, ast_node* exp, typeinfo_t* out_type);


#endif // SEMANTIC_CHECKS_H
