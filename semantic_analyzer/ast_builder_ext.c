
/*
* Projekt: Prekladac jazyka IFJ25
* Soubor: ast_builder_ext.c
* Autori: xkolaca00 (Adam Koláček)
*/

#include "ast_builder_ext.h"
#include "ast_ext.h"
#include "symtable.h"
#include <stdlib.h>

static ast_statement_node_ext* build_if(
    semantic_context_t* ctx,
    if_node* old
){
    // TODO
    return NULL;
}

static ast_statement_node_ext* build_var(
    semantic_context_t* ctx,
    var_node* old
){
    // TODO
    return NULL;
}

ast_statement_node_ext* build_statement_ext(
    semantic_context_t* ctx,
    ast_statement_node* sta
){
    if (!sta) return NULL;

    ast_statement_node_ext* newnode = NULL;

    switch (sta->type) {

    case STA_PROGRAM:
        // TODO
        break;

    case STA_IF:
        newnode = build_if(ctx, (if_node*)sta);
        break;

    case STA_VAR:
        newnode = build_var(ctx, (var_node*)sta);
        break;

    case STA_EXPRESSION_STATEMENT:
        // TODO: vytvořit new exp + obalit statement node
        break;

    default:
        // TODO: implementovat ostatní
        break;
    }

    // napojit next
    if (sta->next)
        newnode->base.next = build_statement_ext(ctx, sta->next);

    return newnode;
}

ast_node_ext* build_expression_ext(
    semantic_context_t* ctx,
    ast_node* exp
){
    if (!exp) return NULL;

    switch (exp->type) {
    case EXP_NUMBER:
        return create_number_node_ext(((number_node*)exp)->token);

    case EXP_LOCAL_ID:
        // TODO: lookup v symtable + vytvořit local_id_node_ext
        return NULL;

    case EXP_BINARY_OP:
        // TODO: build left/right
        return NULL;

    default:
        return NULL;
    }
}
