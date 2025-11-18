/*
 * Projekt: Prekladac jazyka IFJ25
 * Soubor: semantic_checks.c
 * Autori: xkolaca00 (Adam Koláček),
 */

#include "semantic_checks.h"
#include "semantic_errors.h"
#include "semantic_analyzer.h"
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
        symtable_t table = ctx->scopes.items[i]; /* items[i] je symtable_t */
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

    /* zkopírujeme top symtable a poté ho odstraníme z položek */
    symtable_t top_scope = ctx->scopes.items[ctx->scopes.top];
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


/* ---------- checks ---------- */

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


/* Main statement checker */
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

        case STA_IF: {
            semantic_error_t err = check_if_statement(ctx, sta);
            if (err != SEM_OK) return err;
            break;
        }

        case STA_VAR: {
            semantic_error_t err = check_var_decl(ctx, sta);
            if (err != SEM_OK) return err;
            break;
        }

        case STA_WHILE: {
            semantic_error_t err = check_while(ctx, sta);
            if (err != SEM_OK) return err;
            break;
        }

        case STA_RETURN:
            /* TODO: kontrola return typů (musíme sledovat ctx->current_function a signaturu) */
            break; // pokračujeme v dalších statementech

        case STA_EXPRESSION_STATEMENT: {
            expression_statement_node* es = (expression_statement_node*)sta;
            ast_node* exp = es->exp;

            /* zpracování možného přiřazení: v AST je assignment jako binary op s tokenem TT_ASSIGN */
            if (exp && exp->type == EXP_BINARY_OP) {
                binary_op_node* bop = (binary_op_node*)exp;
                if (bop->token.type == TT_ASSIGN) {
                    /* levá strana musí být ID (local nebo global) */
                    if (!bop->left) return SEM_OTHER;

                    typeinfo_t right_type;
                    semantic_error_t err = check_expression(ctx, bop->right, &right_type);
                    if (err != SEM_OK) return err;

                    /* zkontrolovat, že levá je identifikátor */
                    if (bop->left->type == EXP_LOCAL_ID) {
                        local_id_node* lid = (local_id_node*)bop->left;
                        const char* name = lid->token.rt ? lid->token.rt->str : NULL;
                        if (!name) return SEM_OTHER;
                        ST_data* sym = lookup_symbol(ctx, name);
                        if (!sym) return SEM_UNDEFINED_SYMBOL;
                        if (sym->data_type != DT_NONE && sym->data_type != right_type.type) {
                            return SEM_TYPE_MISMATCH;
                        }
                        if (sym->data_type == DT_NONE) sym->data_type = right_type.type;
                        sym->is_initialized = true;
                    } else if (bop->left->type == EXP_GLOBAL_ID) {
                        global_id_node* gid = (global_id_node*)bop->left;
                        const char* name = gid->token.rt ? gid->token.rt->str : NULL;
                        if (!name) return SEM_OTHER;
                        ST_data* sym = lookup_symbol(ctx, name);
                        if (!sym) return SEM_UNDEFINED_SYMBOL;
                        if (sym->data_type != DT_NONE && sym->data_type != right_type.type) {
                            return SEM_TYPE_MISMATCH;
                        }
                        if (sym->data_type == DT_NONE) sym->data_type = right_type.type;
                        sym->is_initialized = true;
                    } else {
                        return SEM_INVALID_ASSIGNMENT;
                    }

                    /* assignment je v pořádku */
                    continue; /* pokračujeme na další statement v seznamu */
                }
            }

            /* jinak jen evaluujeme výraz (s kontrolou typů) */
            {
                typeinfo_t tmp;
                semantic_error_t err = check_expression(ctx, exp, &tmp);
                if (err != SEM_OK) return err;
            }
            break;
        }

        case STA_CLASS: {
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
            break;
        }

        case STA_FUNC:
        case STA_GETTER:
        case STA_SETTER:
            /* TODO: vložit signaturu funkce/getter/setter do aktuálního scope,
               zkontrolovat redefinice a pak projít tělo funkce s nastaveným ctx->current_function. */
            break;

        case STA_BLOCK: {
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
            break;
        }

        default:
            /* neznámý nebo nepodporovaný statement */
            break;
        }
    }

    return SEM_OK;
}


/* Main expression checker (pracuje nad AST z ast.h) */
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

        case EXP_BINARY_OP: {
            binary_op_node* bop = (binary_op_node*)exp;
            /* pokud je to přiřazení, nemělo by sem spadat (řešíme jej v statementu) */
            if (bop->token.type == TT_ASSIGN) {
                /* neočekáváme assignment tady; zpracujeme pravou stranu pro konzistenci */
                typeinfo_t right;
                semantic_error_t err = check_expression(ctx, bop->right, &right);
                if (err != SEM_OK) return err;
                out_type->type = right.type;
                out_type->is_null = right.is_null;
                return SEM_OK;
            }

            /* pro ostatní binární operace: zkontrolovat typy obou operandů */
            typeinfo_t left_t, right_t;
            semantic_error_t err = check_expression(ctx, bop->left, &left_t);
            if (err != SEM_OK) return err;
            err = check_expression(ctx, bop->right, &right_t);
            if (err != SEM_OK) return err;

            /* jednoduchá pravidla (doplnit podle jazyka): např. +,-,*,/ nad numbers */
            if (left_t.type == DT_NUMBER && right_t.type == DT_NUMBER) {
                out_type->type = DT_NUMBER;
                out_type->is_null = false;
                return SEM_OK;
            }

            /* string concatenation nebo srovnání by se sem řešilo dál */
            return SEM_INVALID_BINARY_OP;
        }

        case EXP_UNARY_OP: {
            unary_op_node* uop = (unary_op_node*)exp;
            typeinfo_t operand;
            semantic_error_t err = check_expression(ctx, uop->exp, &operand);
            if (err != SEM_OK) return err;

            /* příklad: logická negace vyžaduje bool */
            if (uop->token.type == TT_NOT) {
                if (operand.type != DT_BOOL) return SEM_INVALID_UNARY_OP;
                out_type->type = DT_BOOL;
                out_type->is_null = false;
                return SEM_OK;
            }

            /* aritmetická unární minus */
            out_type->type = operand.type;
            out_type->is_null = operand.is_null;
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

        case EXP_FUNC_CALL: {
            /* TODO: lookup funkce v symtable, porovnat parametry, nastavit out_type podle signatury */
            function_call_node* call = (function_call_node*)exp;
            const char* name = NULL;
            if (call->id_node && call->id_node->token.rt) name = call->id_node->token.rt->str;
            ST_data* f = name ? lookup_symbol(ctx, name) : NULL;
            if (!f) return SEM_FUNCTION_NOT_DEFINED;
            /* zjednodušeně: pokud je definovaná, použij typ z f */
            out_type->type = f->data_type;
            out_type->is_null = (f->data_type == DT_NULL);
            return SEM_OK;
        }

        case EXP_IFJ_CALL: {
            /* TODO: ověřit built-in Ifj funkce a typy argumentů */
            out_type->type = DT_NONE;
            out_type->is_null = false;
            return SEM_OK;
        }

        default:
            out_type->type = DT_NONE;
            out_type->is_null = false;
            return SEM_OK;
    }
}
