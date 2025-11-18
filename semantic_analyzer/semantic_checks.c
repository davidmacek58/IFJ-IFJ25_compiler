/*
 * Projekt: Prekladac jazyka IFJ25
 * Soubor: semantic_checks.c
 * Autori: xkolaca00 (Adam Koláček),
 */

#include "semantic_checks.h"
#include "semantic_analyzer.h"
#include "semantic_errors.h"
#include "symtable.h"
#include "stack.h"
#include "ast.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


static symtable_t* current_scope(semantic_context_t* ctx) {
    return scope_stack_top(&ctx->scopes);
}


static ST_data* lookup_symbol(semantic_context_t* ctx, const char* name) {
    if (!ctx || !name) return NULL;

    for (int i = ctx->scopes.top; i >= 0; --i) {
        symtable_t table = ctx->scopes.items[i];
        if (!table) continue;
        ST_data* data = symtable_search(table, (char*)name);
        if (data != NULL) return data;
    }
    return NULL;
}


static semantic_error_t push_new_scope(semantic_context_t* ctx) {
    if (!ctx) return SEM_OTHER;

    symtable_t new_scope;
    symtable_init(&new_scope);

    bool ok = scope_stack_push(&ctx->scopes, new_scope);
    if (!ok) {
        symtable_dispose(&new_scope);
        return SEM_OTHER;
    }
    return SEM_OK;
}

static semantic_error_t pop_and_dispose_scope(semantic_context_t* ctx) {
    if (!ctx) return SEM_OTHER;
    if (scope_stack_is_empty(&ctx->scopes)) return SEM_OTHER;

    symtable_t top_scope = *(scope_stack_top(&ctx->scopes));
    scope_stack_pop(&ctx->scopes);

    symtable_dispose(&top_scope);
    return SEM_OK;
}


void semantic_context_init(semantic_context_t* ctx) {
    if (!ctx) return;
    scope_stack_init(&ctx->scopes);

    symtable_t global_scope;
    symtable_init(&global_scope);
    scope_stack_push(&ctx->scopes, global_scope);

    ctx->current_function = NULL;
    ctx->current_class = NULL;
}


void semantic_context_dispose(semantic_context_t* ctx) {
    if (!ctx) return;
    scope_stack_dispose(&ctx->scopes);
    ctx->current_function = NULL;
    ctx->current_class = NULL;
}


static semantic_error_t check_var_decl(semantic_context_t* ctx, ast_statement_node* sta) {
    if (!ctx || !sta) return SEM_OTHER;
    if (sta->type != STA_VAR) return SEM_OTHER;

    var_node* varn = (var_node*)sta;
    if (!varn->id_node) return SEM_OTHER;

    token_t tok = varn->id_node->token;
    const char* name = tok.rt ? tok.rt->str : NULL;
    if (!name) return SEM_OTHER;


    symtable_t* cur = current_scope(ctx);
    if (!cur) return SEM_OTHER;


    ST_data* found = symtable_search(*cur, (char*)name);
    if (found != NULL) {

        return SEM_REDECLARATION;
    }

    ST_data data;
    data.name = NULL;
    if (ctx->scopes.top == 0) data.item_type = ST_GLOBAL_VAR;
    else data.item_type = ST_LOCAL_VAR;

    data.data_type = DT_NONE;
    data.frame_index = -1;
    data.is_initialized = false;
    data.funct_info.param_count = 0;
    data.funct_info.is_defined = false;

    bool ok = symtable_insert(cur, (char*)name, data);
    if (!ok) {
        return SEM_OTHER;
    }

    return SEM_OK;
}

static semantic_error_t check_if_statement(semantic_context_t* ctx, ast_statement_node* sta) {
    if (!ctx || !sta) return SEM_OTHER;
    if (sta->type != STA_IF) return SEM_OTHER;

    if_node* ifn = (if_node*)sta;

    typeinfo_t tinfo;
    semantic_error_t err = check_expression(ctx, ifn->cond, &tinfo);
    if (err != SEM_OK) return err;

    if (tinfo.type != DT_BOOL) return SEM_CONDITION_NOT_BOOL;

    if (ifn->true_b) {
        err = push_new_scope(ctx);
        if (err != SEM_OK) return err;

        err = check_statement(ctx, ifn->true_b);
        if (err != SEM_OK) {
            pop_and_dispose_scope(ctx);
            return err;
        }

        err = pop_and_dispose_scope(ctx);
        if (err != SEM_OK) return err;
    }

    if (ifn->false_b) {
        err = push_new_scope(ctx);
        if (err != SEM_OK) return err;

        err = check_statement(ctx, ifn->false_b);
        if (err != SEM_OK) {
            pop_and_dispose_scope(ctx);
            return err;
        }

        err = pop_and_dispose_scope(ctx);
        if (err != SEM_OK) return err;
    }

    return SEM_OK;
}


static semantic_error_t check_while(semantic_context_t* ctx, ast_statement_node* sta) {
    if (!ctx || !sta) return SEM_OTHER;
    if (sta->type != STA_WHILE) return SEM_OTHER;

    while_node* wn = (while_node*)sta;

    typeinfo_t tinfo;
    semantic_error_t err = check_expression(ctx, wn->cond, &tinfo);
    if (err != SEM_OK) return err;

    if (tinfo.type != DT_BOOL) return SEM_CONDITION_NOT_BOOL;

    if (wn->block) {
        err = push_new_scope(ctx);
        if (err != SEM_OK) return err;

        err = check_statement(ctx, wn->block);
        if (err != SEM_OK) {
            pop_and_dispose_scope(ctx);
            return err;
        }

        err = pop_and_dispose_scope(ctx);
        if (err != SEM_OK) return err;
    }

    return SEM_OK;
}


semantic_error_t check_statement(semantic_context_t* ctx, ast_statement_node* sta) {
    if (!ctx) return SEM_OTHER;
    for (; sta != NULL; sta = sta->next) {

        switch (sta->type) {

        case STA_PROGRAM: {
            program_node* p = (program_node*)sta;
            if (!p) return SEM_OTHER;
            semantic_error_t err = check_statement(ctx, p->start);
            if (err != SEM_OK) return err;
            break;
        }

        case STA_IF:
            {
                semantic_error_t err = check_if_statement(ctx, sta);
                if (err != SEM_OK) return err;
            }
            break;

        case STA_VAR:
            {
                semantic_error_t err = check_var_decl(ctx, sta);
                if (err != SEM_OK) return err;
            }
            break;

        case STA_WHILE:
            {
                semantic_error_t err = check_while(ctx, sta);
                if (err != SEM_OK) return err;
            }
            break;

        case STA_RETURN:
            // TODO: kontrola return typů (musíme sledovat current_function v ctx)
            return SEM_OK;

        case STA_EXPRESSION_STATEMENT:
            // TODO: zkontrolovat výraz (call function, assignment apod.)
            return SEM_OK;

        case STA_CLASS:
            {
                class_node* cn = (class_node*)sta;
                semantic_error_t err = push_new_scope(ctx);
                if (err != SEM_OK) return err;

                err = check_statement(ctx, cn->block);
                if (err != SEM_OK) {
                    pop_and_dispose_scope(ctx);
                    return err;
                }

                err = pop_and_dispose_scope(ctx);
                if (err != SEM_OK) return err;
            }
            break;

        case STA_FUNC:
        case STA_GETTER:
        case STA_SETTER:
            // TODO: vložit do tabulky, kontrola redefinice, atd.
            return SEM_OK;

        case STA_BLOCK:
            {
                block_node* bn = (block_node*)sta;
                semantic_error_t err = push_new_scope(ctx);
                if (err != SEM_OK) return err;

                err = check_statement(ctx, bn->statement_list);
                if (err != SEM_OK) {
                    pop_and_dispose_scope(ctx);
                    return err;
                }

                err = pop_and_dispose_scope(ctx);
                if (err != SEM_OK) return err;
            }
            break;

        default:
            return SEM_OK;
        }
    }

    return SEM_OK;
}


semantic_error_t check_expression(semantic_context_t* ctx, ast_node* exp, typeinfo_t* out_type) {
    if (!ctx || !out_type) return SEM_OTHER;
    out_type->type = DT_NONE;
    out_type->is_null = false;

    if (!exp) {
        out_type->type = DT_NULL;
        out_type->is_null = true;
        return SEM_OK;
    }

    switch (exp->type) {
        case EXP_NUMBER: {
            out_type->type = DT_NUMBER;
            out_type->is_null = false;
            return SEM_OK;
        }

        case EXP_LOCAL_ID: {
            local_id_node* id = (local_id_node*)exp;
            const char* name = id->token.rt ? id->token.rt->str : NULL;
            if (!name) return SEM_OTHER;
            ST_data* sym = lookup_symbol(ctx, name);
            if (!sym) return SEM_UNDEFINED_SYMBOL;
            if (!sym->is_initialized) return SEM_UNINITIALIZED_VARIABLE;
            out_type->type = sym->data_type;
            out_type->is_null = (sym->data_type == DT_NULL);
            return SEM_OK;
        }

        case EXP_GLOBAL_ID: {
            global_id_node* gid = (global_id_node*)exp;
            const char* name = gid->token.rt ? gid->token.rt->str : NULL;
            if (!name) return SEM_OTHER;
            ST_data* sym = lookup_symbol(ctx, name);
            if (!sym) return SEM_UNDEFINED_SYMBOL;
            if (!sym->is_initialized) return SEM_UNINITIALIZED_VARIABLE;
            out_type->type = sym->data_type;
            out_type->is_null = (sym->data_type == DT_NULL);
            return SEM_OK;
        }

        case EXP_BOOL: {
            out_type->type = DT_BOOL;
            out_type->is_null = false;
            return SEM_OK;
        }

        case EXP_NULL: {
            out_type->type = DT_NULL;
            out_type->is_null = true;
            return SEM_OK;
        }

        case EXP_STRING: {
            out_type->type = DT_STRING;
            out_type->is_null = false;
            return SEM_OK;
        }

        default:
            out_type->type = DT_NONE;
            out_type->is_null = false;
            return SEM_OK;
    }
}
