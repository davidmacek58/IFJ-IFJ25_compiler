/*
* Projekt: Prekladac jazyka IFJ25
* Soubor: ast_builder_ext.c
* Autori: xkolaca00 (Adam Koláček)
*/

#include "ast_builder_ext.h"
#include "ast_ext.h"
#include "symtable.h"
#include <stdlib.h>

// --- Statement builders ---

static ast_statement_node_ext* build_program(semantic_context_t* ctx, ast_statement_node* old) {
    program_node_ext* node = malloc(sizeof(program_node_ext));
    if (!node) return NULL;
    node->base.type = STA_PROGRAM_EXT;
    node->base.next = NULL;
    node->start = NULL; // stub, případně zkopírovat statements
    // POTLACENI WARNINGU
    (void)ctx;
    (void)old;
    return (ast_statement_node_ext*)node;
}

static ast_statement_node_ext* build_if(semantic_context_t* ctx, if_node* old) {
    if_node_ext* node = malloc(sizeof(if_node_ext));
    if (!node) return NULL;
    node->base.type = STA_IF_EXT;
    node->base.next = NULL;
    node->cond = NULL;
    node->true_b = NULL;
    node->false_b = NULL;
    (void)ctx;
    (void)old;
    return (ast_statement_node_ext*)node;
}

static ast_statement_node_ext* build_var(semantic_context_t* ctx, var_node* old) {
    var_decl_node_ext* node = malloc(sizeof(var_decl_node_ext));
    if (!node) return NULL;
    node->base.type = STA_VAR_EXT;
    node->base.next = NULL;
    node->id_node = NULL;
    node->type = NULL;
    (void)ctx;
    (void)old;
    return (ast_statement_node_ext*)node;
}

static ast_statement_node_ext* build_expression_statement(semantic_context_t* ctx, expression_statement_node* old) {
    expression_statement_node_ext* node = malloc(sizeof(expression_statement_node_ext));
    if (!node) return NULL;
    node->base.type = STA_EXPRESSION_STATEMENT_EXT;
    node->base.next = NULL;
    node->exp = NULL;
    (void)ctx;
    (void)old;
    return (ast_statement_node_ext*)node;
}

// Generic statement builder
ast_statement_node_ext* build_statement_ext(semantic_context_t* ctx, ast_statement_node* sta) {
    if (!sta) return NULL;

    ast_statement_node_ext* newnode = NULL;

    switch (sta->type) {
        case STA_PROGRAM:
            newnode = build_program(ctx, sta);
            break;
        case STA_IF:
            newnode = build_if(ctx, (if_node*)sta);
            break;
        case STA_VAR:
            newnode = build_var(ctx, (var_node*)sta);
            break;
        case STA_EXPRESSION_STATEMENT:
            newnode = build_expression_statement(ctx, (expression_statement_node*)sta);
            break;
        default:
            newnode = malloc(sizeof(ast_statement_node_ext));
            if (newnode) {
                newnode->type = 0; // unknown type
                newnode->next = NULL;
            }
            break;
    }

    if (sta->next)
        newnode->next = build_statement_ext(ctx, sta->next);

    return newnode;
}

// --- Expression builders ---

ast_node_ext* build_expression_ext(semantic_context_t* ctx, ast_node* exp) {
    if (!exp) return NULL;

    switch (exp->type) {
        case EXP_NUMBER: {
            number_node_ext* node = malloc(sizeof(number_node_ext));
            if (!node) return NULL;
            node->base.type = EXP_NUMBER_EXT;
            node->value = ((number_node*)exp)->value; // copy value
            return (ast_node_ext*)node;
        }
        case EXP_LOCAL_ID: {
            local_id_node_ext* node = malloc(sizeof(local_id_node_ext));
            if (!node) return NULL;
            node->base.type = EXP_LOCAL_ID_EXT;
            node->sym_entry = NULL; // stub, lookup in symtable
            return (ast_node_ext*)node;
        }
        case EXP_BINARY_OP: {
            binary_op_node_ext* node = malloc(sizeof(binary_op_node_ext));
            if (!node) return NULL;
            node->base.type = EXP_BINARY_OP_EXT;
            node->left = build_expression_ext(ctx, ((binary_op_node*)exp)->left);
            node->right = build_expression_ext(ctx, ((binary_op_node*)exp)->right);
            return (ast_node_ext*)node;
        }
        default:
            return NULL;
    }
}
