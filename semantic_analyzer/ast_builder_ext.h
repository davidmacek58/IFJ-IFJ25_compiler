/*
 * Project: IFJ25 Compiler
 * File: ast_builder_ext.h
 * Author: xkolaca00 (Adam Kolacek)
 */

#ifndef AST_BUILDER_H
#define AST_BUILDER_H

#include "ast.h"
#include "ast_ext.h"
#include "semantic_context.h"

/**
 * @brief Transforms a list of raw statements into a list of extended statements.
 * Usually called for function bodies or block contents.
 * * @param current Pointer to the head of the raw statement list.
 * @param ctx Current semantic context (symbol tables, flags).
 * @return Pointer to the head of the extended statement list.
 */
ast_statement_node_ext* build_statement_list(ast_statement_node* current, semantic_context_t* ctx);

/**
 * @brief Transforms a single raw statement into an extended statement.
 * Handles scoping (entering/leaving blocks) and validation.
 * * @param stmt Raw statement node.
 * @param ctx Current semantic context.
 * @return Extended statement node or NULL.
 */
ast_statement_node_ext* build_statement(ast_statement_node* stmt, semantic_context_t* ctx);

/**
 * @brief Transforms a raw expression into an extended expression.
 * Performs checks for undefined variables, function calls, and literal types.
 * * @param expr Raw expression node.
 * @param ctx Current semantic context.
 * @return Extended expression node.
 */
ast_node_ext* build_expression(ast_node* expr, semantic_context_t* ctx);

#endif // AST_BUILDER_H