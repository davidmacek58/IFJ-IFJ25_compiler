/*
* Project: IFJ25 Compiler
* File: ast_builder_ext.c
* Author: xkolaca00 (Adam Kolacek)
*/

#include "ast_builder_ext.h"
#include "semantic_errors.h"
#include "semantic_utils.h"
#include "semantic_context.h"
#include "stack.h"
#include "symtable.h"
#include "ast.h"
#include "ast_ext.h"
#include "token.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Forward declarations
static ast_argument_node_ext* build_arguments(ast_argument_node* old_head, semantic_context_t* ctx);

// --- Helper Functions ---

static ast_argument_node_ext* build_arguments(ast_argument_node* old_head, semantic_context_t* ctx) {
    if (!old_head) return NULL;

    ast_node_ext* new_expr = build_expression(old_head->exp, ctx);
    ast_argument_node_ext* new_node = create_argument_node_ext(new_expr);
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

        case EXP_LOCAL_ID_EXT: {
            local_id_node_ext* n = (local_id_node_ext*)node;
            return n->sym_entry ? n->sym_entry->data_type : DT_NONE;
        }
        case EXP_GLOBAL_ID_EXT: {
            global_id_node_ext* n = (global_id_node_ext*)node;
            return n->sym_entry ? n->sym_entry->data_type : DT_NONE;
        }

        case EXP_FUNC_CALL_EXT: return DT_NONE;

        case EXP_IFJ_CALL_EXT: {
            ifj_call_node_ext* n = (ifj_call_node_ext*)node;
            char* name = safe_get_id(n->func_name_token);
            
            if (strcmp(name, "read_num") == 0 || strcmp(name, "length") == 0 || 
                strcmp(name, "ord") == 0 || strcmp(name, "strcmp") == 0 ||
                strcmp(name, "floor") == 0) return DT_NUMBER;
            
            if (strcmp(name, "read_str") == 0 || strcmp(name, "str") == 0 || 
                strcmp(name, "chr") == 0 || strcmp(name, "substring") == 0) return DT_STRING;
            
            if (strcmp(name, "read_bool") == 0) return DT_BOOL;

            return DT_NULL;
        }

        case EXP_BINARY_OP_EXT: {
            binary_op_node_ext* n = (binary_op_node_ext*)node;
            switch (n->token.type) {
                case TT_MINUS: case TT_DIV: return DT_NUMBER;
                
                // ZMĚNA: Plus vrací NONE, protože může být String i Number
                case TT_PLUS: return DT_NONE; 
                
                // ZMĚNA: Mul vrací NONE, protože String * Number = String
                case TT_MUL: return DT_NONE;

                case TT_LESSER: case TT_GREATER: case TT_LESSER_EQ:
                case TT_GREATER_EQ: case TT_EQUAL: case TT_NOT_EQUAL: return DT_BOOL;
                
                case TT_AND: case TT_OR: return DT_NONE;
                default: return DT_NONE;
            }
        }

        case EXP_UNARY_OP_EXT: {
            unary_op_node_ext* n = (unary_op_node_ext*)node;
            if (n->token.type == TT_NOT) return DT_BOOL; 
            return DT_NUMBER; 
        }

        case EXP_PAREN_EXT: {
            paren_node_ext* n = (paren_node_ext*)node;
            return get_node_type(n->inner);
        }

        default: return DT_NONE;
    }
}

static void check_builtin_arg_type(const char* func_name, int arg_idx, data_type actual, data_type expected) {
    if (actual == DT_NONE) return;
    if (actual != expected) {
        fprintf(stderr, "Semantic Error (5): Builtin '%s' argument %d expects type %d, got %d.\n", 
                func_name, arg_idx + 1, expected, actual);
        exit(SEM_INVALID_IFJ_ARG_TYPE);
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
        case STA_CLASS: {
            class_node* old_cls = (class_node*)stmt;
            ast_statement_node_ext* cls_content = build_statement_list(old_cls->block, ctx);
            block_node_ext* cls_block = (block_node_ext*)create_block_node_ext(cls_content);
            return create_class_node_ext(old_cls->name_token, (ast_statement_node_ext*)cls_block);
        }

        case STA_VAR: {
            var_node* old_var = (var_node*)stmt;
            char* name = safe_get_id(old_var->id_node->token);
            symtable_t* current_scope_ptr = scope_stack_top(&ctx->local_stack);
            symtable_t current_scope = (current_scope_ptr) ? *current_scope_ptr : NULL;

            if (current_scope && symtable_search(current_scope, name)) {
                fprintf(stderr, "Semantic Error (4): Redefinition of variable '%s'.\n", name);
                exit(SEM_REDECLARATION_VAR); 
            }

            ST_data var_data;
            memset(&var_data, 0, sizeof(ST_data));
            var_data.item_type = ST_LOCAL_VAR;
            var_data.is_initialized = true; 
            var_data.data_type = DT_NONE; 

            if (current_scope_ptr) symtable_insert(current_scope_ptr, name, var_data);
            ST_data* stored_data = NULL;
            if (current_scope_ptr) stored_data = symtable_search(*current_scope_ptr, name);

            return create_var_node_ext(
                (local_id_node_ext*)create_local_id_node_ext(old_var->id_node->token, stored_data),
                NULL 
            );
        }

        case STA_BLOCK: {
            block_node* old_block = (block_node*)stmt;
            symtable_t new_scope;
            symtable_init(&new_scope);
            scope_stack_push(&ctx->local_stack, new_scope);

            ast_statement_node_ext* new_list = build_statement_list(old_block->statement_list, ctx);
            block_node_ext* new_block = (block_node_ext*)create_block_node_ext(new_list);
            
            symtable_t* top_ptr = scope_stack_top(&ctx->local_stack);
            if (top_ptr) new_block->symtab = *top_ptr; 

            if (ctx->local_stack.top >= 0) ctx->local_stack.items[ctx->local_stack.top] = NULL;
            scope_stack_pop(&ctx->local_stack);
            return (ast_statement_node_ext*)new_block;
        }

        case STA_EXPRESSION_STATEMENT: {
            expression_statement_node* old_stmt = (expression_statement_node*)stmt;
            
            // --- FIX FOR undecVar2 AND GLOBAL ASSIGNMENT ---
            if (old_stmt->exp->type == EXP_BINARY_OP) {
                binary_op_node* bin = (binary_op_node*)old_stmt->exp;
                if (bin->token.type == TT_ASSIGN) {
                    
                    // Case 1: Local Variable Assignment
                    if (bin->left->type == EXP_LOCAL_ID) {
                        local_id_node* left_id = (local_id_node*)bin->left;
                        char* name = safe_get_id(left_id->token);;

                        ST_data* data = stack_search_all_scopes(&ctx->local_stack, name);
                        
                        if (!data && strncmp(name, "__", 2) == 0) {
                            data = symtable_search(ctx->global_tab, name);
                            if (!data) {
                                ST_data new_global;
                                memset(&new_global, 0, sizeof(ST_data));
                                new_global.item_type = ST_GLOBAL_VAR;
                                new_global.is_initialized = true;
                                new_global.data_type = DT_NONE;
                                symtable_insert(&ctx->global_tab, name, new_global);
                                data = symtable_search(ctx->global_tab, name);
                            }
                        } else if (!data) {
                            fprintf(stderr, "Semantic Error (3): Assignment to undefined variable '%s'.\n", name);
                            exit(SEM_UNDEFINED_VAR);
                        }
                        
                        ast_node_ext* right_expr = build_expression(bin->right, ctx);
                        data_type right_type = get_node_type(right_expr);
                        if (data && right_type != DT_NONE) data->data_type = right_type; 
                        
                        return (ast_statement_node_ext*)create_assignment_node_ext(
                            (local_id_node_ext*)create_local_id_node_ext(left_id->token, data),
                            right_expr
                        );
                    } 
                    
                    // Case 2: Global Variable Assignment (FIX FOR undecVar2)
                    else if (bin->left->type == EXP_GLOBAL_ID) {
                        global_id_node* left_id = (global_id_node*)bin->left;
                        char* name = safe_get_id(left_id->token);

                        ST_data* data = symtable_search(ctx->global_tab, name);
                        if (!data) {
                            // Create global var if not exists
                            ST_data new_global;
                            memset(&new_global, 0, sizeof(ST_data));
                            new_global.item_type = ST_GLOBAL_VAR;
                            new_global.is_initialized = true;
                            new_global.data_type = DT_NONE;
                            symtable_insert(&ctx->global_tab, name, new_global);
                            data = symtable_search(ctx->global_tab, name);
                        }

                        ast_node_ext* right_expr = build_expression(bin->right, ctx);
                        data_type right_type = get_node_type(right_expr);
                        if (data && right_type != DT_NONE) data->data_type = right_type;

                        // We reuse create_local_id_node_ext for the assignment node structure, 
                        // even though it is global data. The generator will handle it based on data item_type.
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

            symtable_t true_scope;
            symtable_init(&true_scope);
            scope_stack_push(&ctx->local_stack, true_scope);

            ast_statement_node_ext* true_list = build_statement_list(old_if->true_b, ctx);
            block_node_ext* true_block_node = (block_node_ext*)create_block_node_ext(true_list);
            
            symtable_t* true_ptr = scope_stack_top(&ctx->local_stack);
            if (true_ptr) true_block_node->symtab = *true_ptr;

            if (ctx->local_stack.top >= 0) ctx->local_stack.items[ctx->local_stack.top] = NULL;
            scope_stack_pop(&ctx->local_stack);
            
            ast_statement_node_ext* new_true = (ast_statement_node_ext*)true_block_node;

            ast_statement_node_ext* new_false = NULL;
            if (old_if->false_b != NULL) {
                symtable_t false_scope;
                symtable_init(&false_scope);
                scope_stack_push(&ctx->local_stack, false_scope);

                ast_statement_node_ext* false_list = build_statement_list(old_if->false_b, ctx);
                block_node_ext* false_block_node = (block_node_ext*)create_block_node_ext(false_list);

                symtable_t* false_ptr = scope_stack_top(&ctx->local_stack);
                if (false_ptr) false_block_node->symtab = *false_ptr;

                if (ctx->local_stack.top >= 0) ctx->local_stack.items[ctx->local_stack.top] = NULL;
                scope_stack_pop(&ctx->local_stack);

                new_false = (ast_statement_node_ext*)false_block_node;
            }

            return create_if_node_ext(new_cond, new_true, new_false);
        }

        case STA_WHILE: {
            while_node* old_while = (while_node*)stmt;
            bool previous_loop_state = ctx->inside_loop;
            ctx->inside_loop = true; 
            ast_node_ext* new_cond = build_expression(old_while->cond, ctx);

            symtable_t while_scope;
            symtable_init(&while_scope);
            scope_stack_push(&ctx->local_stack, while_scope);

            ast_statement_node_ext* body_list = build_statement_list(old_while->block, ctx);
            block_node_ext* body_block = (block_node_ext*)create_block_node_ext(body_list);

            symtable_t* top_ptr = scope_stack_top(&ctx->local_stack);
            if (top_ptr) body_block->symtab = *top_ptr;

            if (ctx->local_stack.top >= 0) ctx->local_stack.items[ctx->local_stack.top] = NULL;
            scope_stack_pop(&ctx->local_stack);

            ast_statement_node_ext* new_block = (ast_statement_node_ext*)body_block;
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
            char* func_name = old_func->name_token.rt->str;
            const char* prev_func = ctx->current_func_name;
            ctx->current_func_name = func_name;

            symtable_t func_scope;
            symtable_init(&func_scope);
            scope_stack_push(&ctx->local_stack, func_scope);

            ast_param_node* old_param = old_func->params;
            ast_param_node_ext* new_params_head = NULL;
            ast_param_node_ext** ptr_next = &new_params_head;

            while (old_param != NULL) {
                char* param_name = old_param->id->token.rt->str;
                symtable_t* current_scope_ptr = scope_stack_top(&ctx->local_stack);
                
                ST_data param_data;
                memset(&param_data, 0, sizeof(ST_data));
                param_data.item_type = ST_FUNCT_PARAM;
                param_data.is_initialized = true;
                param_data.data_type = DT_NONE;
                
                if (current_scope_ptr) symtable_insert(current_scope_ptr, param_name, param_data);
                ST_data* stored = (current_scope_ptr) ? symtable_search(*current_scope_ptr, param_name) : NULL;

                local_id_node_ext* param_id = (local_id_node_ext*)create_local_id_node_ext(old_param->id->token, stored);
                ast_param_node_ext* new_param = create_param_node_ext(param_id);
                
                *ptr_next = new_param;
                ptr_next = &new_param->next;
                old_param = old_param->next;
            }

            ast_statement_node_ext* body_list = NULL;
            if (old_func->block != NULL) {
                body_list = build_statement_list(old_func->block, ctx);
            }
            block_node_ext* body_block = (block_node_ext*)create_block_node_ext(body_list);
            symtable_t* top_ptr = scope_stack_top(&ctx->local_stack);
            ast_statement_node_ext* new_body = (ast_statement_node_ext*)body_block;
            
            function_node_ext* new_func_node = (function_node_ext*)create_function_node_ext(
                old_func->name_token, new_params_head, new_body
            );
            new_func_node->sym_entry = symtable_search(ctx->global_tab, func_name);
            if (top_ptr) new_func_node->symtab = *top_ptr;

            if (ctx->local_stack.top >= 0) ctx->local_stack.items[ctx->local_stack.top] = NULL;
            scope_stack_pop(&ctx->local_stack);
            ctx->current_func_name = prev_func;

            return (ast_statement_node_ext*)new_func_node;
        }

        case STA_GETTER: {
            getter_node* old_getter = (getter_node*)stmt;
            char* func_name = safe_get_id(old_getter->name_token);
            const char* prev_func = ctx->current_func_name;
            ctx->current_func_name = func_name;

            symtable_t getter_scope;
            symtable_init(&getter_scope);
            scope_stack_push(&ctx->local_stack, getter_scope);

            ast_statement_node_ext* body_list = NULL;
            if (old_getter->block != NULL) {
                body_list = build_statement_list(old_getter->block, ctx);
            }
            block_node_ext* body_block = (block_node_ext*)create_block_node_ext(body_list);
            symtable_t* top_ptr = scope_stack_top(&ctx->local_stack);
            ast_statement_node_ext* new_body = (ast_statement_node_ext*)body_block;
            
            getter_node_ext* new_getter_node = (getter_node_ext*)create_getter_node_ext(
                old_getter->name_token, new_body
            );
            new_getter_node->sym_entry = symtable_search(ctx->global_tab, func_name);
            if (top_ptr) new_getter_node->symtab = *top_ptr; 

            if (ctx->local_stack.top >= 0) ctx->local_stack.items[ctx->local_stack.top] = NULL;
            scope_stack_pop(&ctx->local_stack);
            ctx->current_func_name = prev_func;

            return (ast_statement_node_ext*)new_getter_node;
        }

        case STA_SETTER: {
            setter_node* old_setter = (setter_node*)stmt;
            char* func_name = safe_get_id(old_setter->name_token);
            const char* prev_func = ctx->current_func_name;
            ctx->current_func_name = func_name;

            symtable_t setter_scope;
            symtable_init(&setter_scope);
            scope_stack_push(&ctx->local_stack, setter_scope);
            ast_param_node_ext* new_param_node = NULL;
            if (old_setter->param) {
                char* param_name = safe_get_id(old_setter->param->token);
                symtable_t* current_scope_ptr = scope_stack_top(&ctx->local_stack);
                ST_data param_data;
                memset(&param_data, 0, sizeof(ST_data));
                param_data.item_type = ST_FUNCT_PARAM;
                param_data.is_initialized = true;
                param_data.data_type = DT_NONE;
                if (current_scope_ptr) symtable_insert(current_scope_ptr, param_name, param_data);
                ST_data* stored = (current_scope_ptr) ? symtable_search(*current_scope_ptr, param_name) : NULL;
                local_id_node_ext* param_id = (local_id_node_ext*)create_local_id_node_ext(old_setter->param->token, stored);
                new_param_node = create_param_node_ext(param_id);
            }

            ast_statement_node_ext* body_list = NULL;
            if (old_setter->block != NULL) {
                body_list = build_statement_list(old_setter->block, ctx);
            }
            block_node_ext* body_block = (block_node_ext*)create_block_node_ext(body_list);
            symtable_t* top_ptr = scope_stack_top(&ctx->local_stack);
            ast_statement_node_ext* new_body = (ast_statement_node_ext*)body_block;

            setter_node_ext* new_setter_node = (setter_node_ext*)create_setter_node_ext(
                old_setter->name_token, new_param_node, new_body
            );
            new_setter_node->sym_entry = symtable_search(ctx->global_tab, func_name);
            if (top_ptr) new_setter_node->symtab = *top_ptr;

            if (ctx->local_stack.top >= 0) ctx->local_stack.items[ctx->local_stack.top] = NULL;
            scope_stack_pop(&ctx->local_stack);
            ctx->current_func_name = prev_func;

            return (ast_statement_node_ext*)new_setter_node;
        }

        default: return NULL;
    }
}

ast_node_ext* build_expression(ast_node* expr, semantic_context_t* ctx) {
    if (!expr) return NULL;

    switch (expr->type) {
        case EXP_LOCAL_ID: {
            local_id_node* old_id = (local_id_node*)expr;
            char* name = safe_get_id(old_id->token);
            ST_data* data = stack_search_all_scopes(&ctx->local_stack, name);
            if (!data && strncmp(name, "__", 2) == 0) data = symtable_search(ctx->global_tab, name);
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

            if (strcmp(func_name, "Ifj.write") != 0) {
                if (arg_count != func_data->funct_info.param_count) {
                    fprintf(stderr, "Semantic Error (5): Function '%s' expects %d args, got %d.\n", 
                            func_name, func_data->funct_info.param_count, arg_count);
                    exit(SEM_WRONG_ARG_COUNT); 
                }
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
                    // FIX FOR ERROR 6 (String Concat):
                    case TT_PLUS:
                        if (!((t1 == DT_NUMBER && t2 == DT_NUMBER) || (t1 == DT_STRING && t2 == DT_STRING))) {
                            fprintf(stderr, "Semantic Error (6): Invalid operands for '+' (Num+Num or Str+Str).\n");
                            exit(SEM_TYPE_MISMATCH);
                        }
                        break;
                    
                    // FIX FOR ERROR 6 (String Mult):
                    case TT_MUL:
                        if ( (t1 == DT_NUMBER && t2 == DT_NUMBER) || 
                            (t1 == DT_STRING && t2 == DT_NUMBER) || 
                            (t1 == DT_NUMBER && t2 == DT_STRING) ) {
                            // OK
                        } else {
                            fprintf(stderr, "Semantic Error (6): Invalid operands for '*'.\n");
                            exit(SEM_TYPE_MISMATCH);
                        }
                        break;

                    case TT_MINUS: case TT_DIV:
                        if (t1 != DT_NUMBER || t2 != DT_NUMBER) {
                            fprintf(stderr, "Semantic Error (6): Arithmetic operators require Number operands.\n");
                            exit(SEM_TYPE_MISMATCH);
                        }
                        break;
                    case TT_LESSER: case TT_GREATER: case TT_LESSER_EQ: case TT_GREATER_EQ:
                        if (t1 != DT_NUMBER || t2 != DT_NUMBER) {
                            fprintf(stderr, "Semantic Error (6): Relational operators require Number operands.\n");
                            exit(SEM_TYPE_MISMATCH);
                        }
                        break;
                    case TT_AND: case TT_OR: break;
                    case TT_EQUAL: case TT_NOT_EQUAL: break;
                    default: break;
                }
            }
            return create_binary_op_node_ext(old_bin->token, left, right);
        }
        
        case EXP_UNARY_OP: {
                unary_op_node* old_unary = (unary_op_node*)expr;
                ast_node_ext* operand = build_expression(old_unary->exp, ctx);
                data_type t = get_node_type(operand);

                if (old_unary->token.type == TT_NOT) { 
                }
                else if (old_unary->token.type == TT_MINUS) {
                    if (t != DT_NONE && t != DT_NUMBER) {
                        fprintf(stderr, "Semantic Error (6): Unary minus requires Number operand.\n");
                        exit(SEM_TYPE_MISMATCH);
                    }
                }
                return create_unary_op_node_ext(old_unary->token, operand);
        }

        case EXP_NUMBER: return create_number_node_ext(((number_node*)expr)->token);
        case EXP_STRING: return create_string_node_ext(((string_node*)expr)->token);
        case EXP_NULL:   return create_null_node_ext(((null_node*)expr)->token);
        case EXP_BOOL:   return create_bool_node_ext(((bool_node*)expr)->token, ((bool_node*)expr)->value);
        
        case EXP_GLOBAL_ID: {
            global_id_node* old_glob = (global_id_node*)expr;
            char* name = safe_get_id(old_glob->token); 
            ST_data* data = symtable_search(ctx->global_tab, name);
            
            if (!data) {
                ST_data new_global;
                memset(&new_global, 0, sizeof(ST_data));
                new_global.item_type = ST_GLOBAL_VAR;
                new_global.is_initialized = true;
                new_global.data_type = DT_NONE;
                symtable_insert(&ctx->global_tab, name, new_global);
                data = symtable_search(ctx->global_tab, name);
            }
            return create_global_id_node_ext(old_glob->token, data);
        }

        case EXP_IFJ_CALL: {
            ifj_call_node* old_call = (ifj_call_node*)expr;
            char* short_name = safe_get_id(old_call->func_name_token);
            size_t len = strlen(short_name) + 5; 
            char* full_name = calloc(len, sizeof(char));
            if (!full_name) {
                fprintf(stderr, "Internal Error: Calloc failed.\n");
                exit(99);
            }
            snprintf(full_name, len, "Ifj.%s", short_name);
            ST_data* func_data = symtable_search(ctx->global_tab, full_name);
            free(full_name); 

            if (!func_data) {
                fprintf(stderr, "Semantic Error (3): Undefined builtin function 'Ifj.%s'.\n", short_name);
                exit(SEM_UNDEFINED_FUNC);
            }

            ast_argument_node_ext* new_args = build_arguments(old_call->args_head, ctx);
            int arg_count = 0;
            ast_argument_node_ext* tmp = new_args;
            while(tmp) { arg_count++; tmp = tmp->next; }

            if (strcmp(short_name, "write") == 0) {
                if (arg_count < 1) {
                    fprintf(stderr, "Semantic Error (5): Ifj.write requires at least 1 argument.\n");
                    exit(SEM_WRONG_ARG_COUNT);
                }
            } else {
                if (arg_count != func_data->funct_info.param_count) {
                    fprintf(stderr, "Semantic Error (5): Builtin 'Ifj.%s' expects %d args, got %d.\n", 
                            short_name, func_data->funct_info.param_count, arg_count);
                    exit(SEM_WRONG_ARG_COUNT); 
                }
            }

            tmp = new_args;
            int idx = 0;
            while (tmp) {
                data_type arg_type = get_node_type(tmp->exp);
                if (strcmp(short_name, "length") == 0) check_builtin_arg_type("length", idx, arg_type, DT_STRING);
                else if (strcmp(short_name, "floor") == 0) check_builtin_arg_type("floor", idx, arg_type, DT_NUMBER);
                else if (strcmp(short_name, "chr") == 0) check_builtin_arg_type("chr", idx, arg_type, DT_NUMBER);
                else if (strcmp(short_name, "ord") == 0) {
                    if (idx == 0) check_builtin_arg_type("ord", idx, arg_type, DT_STRING);
                    if (idx == 1) check_builtin_arg_type("ord", idx, arg_type, DT_NUMBER);
                }
                else if (strcmp(short_name, "substring") == 0) {
                    if (idx == 0) check_builtin_arg_type("substring", idx, arg_type, DT_STRING);
                    if (idx == 1) check_builtin_arg_type("substring", idx, arg_type, DT_NUMBER);
                    if (idx == 2) check_builtin_arg_type("substring", idx, arg_type, DT_NUMBER);
                }
                else if (strcmp(short_name, "strcmp") == 0) check_builtin_arg_type("strcmp", idx, arg_type, DT_STRING);
                tmp = tmp->next;
                idx++;
            }
            
            ast_node_ext* node = create_ifj_call_node_ext(old_call->func_name_token, new_args);
            ((ifj_call_node_ext*)node)->builtin_info = func_data;
            return node;
        }

        case EXP_TYPE: {
            type_node* old_type = (type_node*)expr;
            return create_type_node_ext(old_type->token, NULL);
        }
        default: return NULL;
    }
}