
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: semantic-analyzer.h
*Autori: xkolaca00 (Adam Koláček),
*/


#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "ast.h"
#include "semantic_errors.h"
#include "stack.h"
#include "ast_ext.h"


typedef struct semantic_context_t {
    scope_stack_t scopes;
    data_type current_return_type;
    bool inside_function;
    symtable_t global_scope;
    function_node* current_function;
    class_node* current_class;
} semantic_context_t;

char* my_strdup(const char* s);

void init_semantic_context(semantic_context_t* ctx);

semantic_error_t semantic_analyze(ast_statement_node* root, ast_statement_node_ext** out_ext);

#endif

