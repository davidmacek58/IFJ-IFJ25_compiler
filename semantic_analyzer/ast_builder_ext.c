/*
* Projekt: IFJ25 Compiler
* Soubor: ast_builder_ext.c
* Autor: xkolaca00 (Adam Kolacek)
*/

#include "ast_builder_ext.h"
#include "semantic_errors.h"
#include "semantic_utils.h"
#include "semantic_context.h"

// --- Externí závislosti od kolegů ---
#include "stack.h"
#include "symtable.h"
#include "ast.h"
#include "ast_ext.h"
#include "token.h"

// --- Standardní knihovny ---
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Forward deklarace
static ast_argument_node_ext* build_arguments(ast_argument_node* old_head, semantic_context_t* ctx);

static ast_argument_node_ext* build_arguments(ast_argument_node* old_head, semantic_context_t* ctx) {
    if (!old_head) return NULL;

    // 1. Transformace výrazu uvnitř argumentu
    ast_node_ext* new_expr = build_expression(old_head->exp, ctx);
    
    // 2. Vytvoření nového uzlu argumentu
    ast_argument_node_ext* new_node = create_argument_node_ext(new_expr);
    
    // 3. Rekurzivní volání
    new_node->next = build_arguments(old_head->next, ctx);
    
    return new_node;
}

static char* safe_get_id(token_t t) {
    if (t.rt == NULL) {
        fprintf(stderr, "INTERNAL ERROR: Token type %d has no raw data (rt is NULL)!\n", t.type);
        exit(SEM_INTERNAL_ERROR); 
    }
    if (t.rt->str == NULL) {
        fprintf(stderr, "INTERNAL ERROR: Token raw data has no string!\n");
        exit(SEM_INTERNAL_ERROR); 
    }
    return t.rt->str;
}

static data_type get_node_type(ast_node_ext* node) {
    if (!node) return DT_NONE;

    switch (node->type) {
        case EXP_NUMBER_EXT: return DT_NUMBER;
        case EXP_STRING_EXT: return DT_STRING;
        case EXP_BOOL_EXT:   return DT_BOOL;
        case EXP_NULL_EXT:   return DT_NULL;
        default: return DT_NONE; 
    }
}

ast_statement_node_ext* build_statement_list(ast_statement_node* current, semantic_context_t* ctx) {
    if (current == NULL) return NULL;

    ast_statement_node_ext* new_stmt = build_statement(current, ctx);
    
    if (new_stmt != NULL) {
        new_stmt->next = build_statement_list(current->next, ctx);
        return new_stmt;
    } else {
        return build_statement_list(current->next, ctx);
    }
}

ast_statement_node_ext* build_statement(ast_statement_node* stmt, semantic_context_t* ctx) {
    if (!stmt) return NULL;

    switch (stmt->type) {
        case STA_VAR: {
            var_node* old_var = (var_node*)stmt;
            
            // Dereference rt->str pro získání názvu
            char* name = old_var->id_node->token.rt->str;

            // 1. Kontrola redefinice
            symtable_t* current_scope_ptr = scope_stack_top(&ctx->local_stack);
            symtable_t current_scope = (current_scope_ptr) ? *current_scope_ptr : NULL;

            if (current_scope && symtable_search(current_scope, name)) {
                fprintf(stderr, "Semantic Error (4): Redefinition of variable '%s'.\n", name);
                exit(SEM_REDECLARATION_VAR); 
            }

            // 2. Příprava dat
            ST_data var_data;
            memset(&var_data, 0, sizeof(ST_data));
            var_data.item_type = ST_LOCAL_VAR;
            var_data.is_initialized = true; 
            var_data.data_type = DT_NULL;

            // 3. Vložení do tabulky
            if (current_scope_ptr) {
                symtable_insert(current_scope_ptr, name, var_data);
            }

            // 4. Získání pointeru na data
            ST_data* stored_data = NULL;
            if (current_scope_ptr) {
                stored_data = symtable_search(*current_scope_ptr, name);
            }

            // 5. Vytvoření uzlu
            return create_var_node_ext(
                (local_id_node_ext*)create_local_id_node_ext(old_var->id_node->token, stored_data),
                NULL 
            );
        }

        case STA_BLOCK: {
            block_node* old_block = (block_node*)stmt;

            // Nový scope
            symtable_t new_scope;
            symtable_init(&new_scope);
            scope_stack_push(&ctx->local_stack, new_scope);

            // Transformace vnitřku
            ast_statement_node_ext* new_list = build_statement_list(old_block->statement_list, ctx);

            // Vytvoření bloku
            block_node_ext* new_block = (block_node_ext*)create_block_node_ext(new_list);
            
            // Uložení tabulky do AST
            symtable_t* top_ptr = scope_stack_top(&ctx->local_stack);
            if (top_ptr) {
                new_block->symtab = *top_ptr; 
            }

            // POP (trik s NULL proti smazání)
            if (ctx->local_stack.top >= 0) {
                ctx->local_stack.items[ctx->local_stack.top] = NULL;
            }
            scope_stack_pop(&ctx->local_stack);

            return (ast_statement_node_ext*)new_block;
        }

        case STA_EXPRESSION_STATEMENT: {
            expression_statement_node* old_stmt = (expression_statement_node*)stmt;
            
            if (old_stmt->exp->type == EXP_BINARY_OP) {
                binary_op_node* bin = (binary_op_node*)old_stmt->exp;
                if (bin->token.type == TT_ASSIGN) {
                    if (bin->left->type == EXP_LOCAL_ID) {
                        local_id_node* left_id = (local_id_node*)bin->left;
                        char* name = safe_get_id(left_id->token);;

                        ST_data* data = stack_search_all_scopes(&ctx->local_stack, name);
                        
                        // Implicitní globální definice
                        if (!data && strncmp(name, "__", 2) == 0) {
                            data = symtable_search(ctx->global_tab, name);
                            if (!data) {
                                ST_data new_global;
                                memset(&new_global, 0, sizeof(ST_data));
                                new_global.item_type = ST_GLOBAL_VAR;
                                new_global.is_initialized = true;
                                symtable_insert(&ctx->global_tab, name, new_global);
                                data = symtable_search(ctx->global_tab, name);
                            }
                        } else if (!data) {
                            fprintf(stderr, "Semantic Error (3): Assignment to undefined variable '%s'.\n", name);
                            exit(SEM_UNDEFINED_VAR);
                        }
                        
                        ast_node_ext* right_expr = build_expression(bin->right, ctx);
                        
                        return (ast_statement_node_ext*)create_assignment_node_ext(
                            (local_id_node_ext*)create_local_id_node_ext(left_id->token, data),
                            right_expr
                        );
                    }
                }
            }
            
            ast_node_ext* new_exp = build_expression(old_stmt->exp, ctx);
            return create_expression_statement_node_ext(new_exp);
        }

        case STA_IF: {
            if_node* old_if = (if_node*)stmt;

            ast_node_ext* new_cond = build_expression(old_if->cond, ctx);
            ast_statement_node_ext* new_true = build_statement(old_if->true_b, ctx);
            ast_statement_node_ext* new_false = NULL;
            if (old_if->false_b != NULL) {
                new_false = build_statement(old_if->false_b, ctx);
            }

            return create_if_node_ext(new_cond, new_true, new_false);
        }

        case STA_WHILE: {
            while_node* old_while = (while_node*)stmt;

            bool previous_loop_state = ctx->inside_loop;
            ctx->inside_loop = true; 

            ast_node_ext* new_cond = build_expression(old_while->cond, ctx);
            ast_statement_node_ext* new_block = build_statement(old_while->block, ctx);

            ctx->inside_loop = previous_loop_state;

            return create_while_node_ext(new_cond, new_block);
        }

        case STA_RETURN: {
            return_node* old_ret = (return_node*)stmt;

            if (ctx->current_func_name == NULL) {
                fprintf(stderr, "Semantic Error (10): Return statement outside of function.\n");
                exit(SEM_RETURN_OUTSIDE_FUNCTION);
            }

            ast_node_ext* new_expr = NULL;
            if (old_ret->exp != NULL) {
                new_expr = build_expression(old_ret->exp, ctx);
            }

            return create_return_node_ext(new_expr);
        }

        case STA_FUNC: {
            function_node* old_func = (function_node*)stmt;
            // OPRAVA: Přístup přes rt (raw_token)
            char* func_name = old_func->name_token.rt->str;

            // 1. Nastavíme kontext (aby RETURN věděl, kde je)
            const char* prev_func = ctx->current_func_name;
            ctx->current_func_name = func_name;

            // 2. Vytvoření nového scope pro parametry a tělo funkce
            symtable_t func_scope;
            symtable_init(&func_scope);
            scope_stack_push(&ctx->local_stack, func_scope);

            // 3. Zpracování parametrů (vložit je do scope jako lokální proměnné)
            ast_param_node* old_param = old_func->params;
            ast_param_node_ext* new_params_head = NULL;
            ast_param_node_ext** ptr_next = &new_params_head;

            while (old_param != NULL) {
                // OPRAVA: rt->str
                char* param_name = old_param->id->token.rt->str;

                // Kontrola redefinice parametru (Chyba 4)
                symtable_t* current_scope_ptr = scope_stack_top(&ctx->local_stack);
                if (current_scope_ptr && symtable_search(*current_scope_ptr, param_name)) {
                    fprintf(stderr, "Semantic Error (4): Duplicate parameter name '%s'.\n", param_name);
                    exit(SEM_REDECLARATION_VAR);
                }

                // Vložení parametru do tabulky
                ST_data param_data;
                memset(&param_data, 0, sizeof(ST_data));
                param_data.item_type = ST_FUNCT_PARAM; 
                param_data.is_initialized = true;      
                param_data.data_type = DT_NULL;        

                if (current_scope_ptr) {
                    symtable_insert(current_scope_ptr, param_name, param_data);
                }
                
                // Vytvoření uzlu pro extended AST
                ST_data* stored = NULL;
                if (current_scope_ptr) {
                    stored = symtable_search(*current_scope_ptr, param_name);
                }
                
                local_id_node_ext* param_id = (local_id_node_ext*)create_local_id_node_ext(old_param->id->token, stored);
                ast_param_node_ext* new_param = create_param_node_ext(param_id);
                
                *ptr_next = new_param;
                ptr_next = &new_param->next;

                old_param = old_param->next;
            }

            // 4. Zpracování těla funkce
            ast_statement_node_ext* new_body = NULL;
            if (old_func->block != NULL) {
                // Tady se rekurzivně spustí kontrola vnitřku funkce!
                // STA_BLOCK si vytvoří vlastní scope, což je v pořádku (blok uvnitř funkce).
                new_body = build_statement(old_func->block, ctx);
            }

            // 5. Uložení scope do funkce
            symtable_t* top_ptr = scope_stack_top(&ctx->local_stack);
            
            // 6. Vytvoření uzlu
            function_node_ext* new_func_node = (function_node_ext*)create_function_node_ext(
                old_func->name_token, 
                new_params_head, 
                new_body
            );
            
            // Link na globální definici
            new_func_node->sym_entry = symtable_search(ctx->global_tab, func_name);
            
            if (top_ptr) new_func_node->symtab = *top_ptr;

            // Úklid (Trik s NULL)
            if (ctx->local_stack.top >= 0) ctx->local_stack.items[ctx->local_stack.top] = NULL;
            scope_stack_pop(&ctx->local_stack);

            // Obnovení kontextu
            ctx->current_func_name = prev_func;

            return (ast_statement_node_ext*)new_func_node;
        }
        default: return NULL;
    }
}

ast_node_ext* build_expression(ast_node* expr, semantic_context_t* ctx) {
    if (!expr) return NULL;

    switch (expr->type) {
        case EXP_LOCAL_ID: {
            local_id_node* old_id = (local_id_node*)expr;
            char* name = old_id->token.rt->str;

            ST_data* data = stack_search_all_scopes(&ctx->local_stack, name);

            if (!data && strncmp(name, "__", 2) == 0) {
                data = symtable_search(ctx->global_tab, name);
            }

            if (!data && strncmp(name, "__", 2) != 0) {
                fprintf(stderr, "Semantic Error (3): Undefined variable '%s'.\n", name);
                exit(SEM_UNDEFINED_VAR);
            }

            return create_local_id_node_ext(old_id->token, data);
        }

        case EXP_FUNC_CALL: {
            function_call_node* old_call = (function_call_node*)expr;
            char* func_name = old_call->id_node->token.rt->str;

            ST_data* func_data = symtable_search(ctx->global_tab, func_name);
            
            if (!func_data) {
                fprintf(stderr, "Semantic Error (3): Call to undefined function '%s'.\n", func_name);
                exit(SEM_UNDEFINED_FUNC); 
            }

            int arg_count = 0;
            ast_argument_node* tmp = old_call->args_head;
            while(tmp) { arg_count++; tmp = tmp->next; }

            if (arg_count != func_data->funct_info.param_count) {
                fprintf(stderr, "Semantic Error (5): Function '%s' expects %d args, got %d.\n", 
                        func_name, func_data->funct_info.param_count, arg_count);
                exit(SEM_WRONG_ARG_COUNT); 
            }

            ast_argument_node_ext* new_args = build_arguments(old_call->args_head, ctx);

            function_call_node_ext* new_call = (function_call_node_ext*)create_function_call_node_ext(NULL, new_args);
            new_call->sym_entry = func_data;
            new_call->id_node = (local_id_node_ext*)create_local_id_node_ext(old_call->id_node->token, NULL);

            return (ast_node_ext*)new_call;
        }

        case EXP_BINARY_OP: {
            binary_op_node* old_bin = (binary_op_node*)expr;

            ast_node_ext* left = build_expression(old_bin->left, ctx);
            ast_node_ext* right = build_expression(old_bin->right, ctx);

            data_type t1 = get_node_type(left);
            data_type t2 = get_node_type(right);

            if (t1 != DT_NONE && t2 != DT_NONE) {
                switch (old_bin->token.type) {
                    case TT_PLUS:
                        if (!((t1 == DT_NUMBER && t2 == DT_NUMBER) || (t1 == DT_STRING && t2 == DT_STRING))) {
                            fprintf(stderr, "Semantic Error (6): Invalid operands for '+' (Num+Num or Str+Str required).\n");
                            exit(SEM_TYPE_MISMATCH);
                        }
                        break;
                    case TT_MINUS:
                    case TT_DIV:
                        if (t1 != DT_NUMBER || t2 != DT_NUMBER) {
                            fprintf(stderr, "Semantic Error (6): Arithmetic operators require Number operands.\n");
                            exit(SEM_TYPE_MISMATCH);
                        }
                        break;
                    case TT_MUL:
                        if (!((t1 == DT_NUMBER && t2 == DT_NUMBER) || (t1 == DT_STRING && t2 == DT_NUMBER))) {
                            fprintf(stderr, "Semantic Error (6): Invalid operands for '*' (Num*Num or Str*Num).\n");
                            exit(SEM_TYPE_MISMATCH);
                        }
                        break;
                    case TT_LESSER:
                    case TT_GREATER:
                    case TT_LESSER_EQ:
                    case TT_GREATER_EQ:
                        if (t1 != DT_NUMBER || t2 != DT_NUMBER) {
                            fprintf(stderr, "Semantic Error (6): Relational operators require Number operands.\n");
                            exit(SEM_TYPE_MISMATCH);
                        }
                        break;
                    case TT_AND:
                    case TT_OR:
                    case TT_EQUAL:
                    case TT_NOT_EQUAL:
                        break;
                    default: break;
                }
            }
            return create_binary_op_node_ext(old_bin->token, left, right);
        }
        
        case EXP_NUMBER:
            return create_number_node_ext(((number_node*)expr)->token);
        
        case EXP_STRING:
            return create_string_node_ext(((string_node*)expr)->token);

        // --- ZDE JE IMPLEMENTOVANÝ BÝVALÝ TODO ---
        case EXP_NULL:
            return create_null_node_ext(((null_node*)expr)->token);

        case EXP_BOOL: {
                bool_node* b = (bool_node*)expr;
                return create_bool_node_ext(b->token, b->value);
        }

        case EXP_UNARY_OP: {
                unary_op_node* old_unary = (unary_op_node*)expr;
                ast_node_ext* operand = build_expression(old_unary->exp, ctx);
                
                // Statická kontrola pro unární operátory (volitelné)
                /*
                data_type t = get_node_type(operand);
                if (t != DT_NONE && old_unary->token.type == TT_NOT && t != DT_BOOL) { ... }
                */
                
                return create_unary_op_node_ext(old_unary->token, operand);
        }
        
        default: return NULL;
    }
}