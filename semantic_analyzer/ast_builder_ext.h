
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: ast_builder_ext.h
*Autori: xkolaca00 (Adam Koláček),
*/

#ifndef AST_BUILDER_EXT_H
#define AST_BUILDER_EXT_H

#include "ast.h"
#include "ast_ext.h"
#include "semantic_analyzer.h"

ast_statement_node_ext* build_statement_ext(semantic_context_t* ctx, ast_statement_node* sta);

ast_node_ext* build_expression_ext(semantic_context_t* ctx, ast_node* exp);

ast_statement_node_ext* build_program(semantic_context_t* ctx, ast_statement_node* old);

#endif // AST_BUILDER_EXT_H