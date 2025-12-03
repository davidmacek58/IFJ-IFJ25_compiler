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

static ast_argument_node_ext* build_arguments(ast_argument_node* old_head, semantic_context_t* ctx);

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
        // Literals
        case EXP_NUMBER_EXT: return DT_NUMBER;
        case EXP_STRING_EXT: return DT_STRING;
        case EXP_BOOL_EXT:   return DT_BOOL;
        case EXP_NULL_EXT:   return DT_NULL;

        // Identifiers - type taken from symbol table
        case EXP_LOCAL_ID_EXT: {
            local_id_node_ext* n = (local_id_node_ext*)node;
            return n->sym_entry ? n->sym_entry->data_type : DT_NONE;
        }
        case EXP_GLOBAL_ID_EXT: {
            global_id_node_ext* n = (global_id_node_ext*)node;
            return n->sym_entry ? n->sym_entry->data_type : DT_NONE;
        }

        // Function calls - return type of function
        case EXP_FUNC_CALL_EXT: {
            function_call_node_ext* n = (function_call_node_ext*)node;
            return n->sym_entry ? n->sym_entry->data_type : DT_NULL; 
        }
        case EXP_IFJ_CALL_EXT: {
            ifj_call_node_ext* n = (ifj_call_node_ext*)node;
            return n->builtin_info ? n->builtin_info->data_type : DT_NULL;
        }

        // Binary operation result
        case EXP_BINARY_OP_EXT: {
            binary_op_node_ext* n = (binary_op_node_ext*)node;
            switch (n->token.type) {
                // Arithmetic returns Number (or String for +)
                // Simplified here: if not sure (due to +), return Number,
                // exact checking done in build_expression
                case TT_MINUS: 
                case TT_MUL: 
                case TT_DIV: 
                    return DT_NUMBER;
                case TT_PLUS: 
                    return DT_NUMBER;
                    
                // Relational and Logical operators ALWAYS return Bool
                case TT_LESSER:
                case TT_GREATER:
                case TT_LESSER_EQ:
                case TT_GREATER_EQ:
                case TT_EQUAL:
                case TT_NOT_EQUAL:
                case TT_AND:
                case TT_OR:
                    return DT_BOOL;
                
                default: return DT_NONE;
            }
        }

        // Unary operation result
        case EXP_UNARY_OP_EXT: {
            unary_op_node_ext* n = (unary_op_node_ext*)node;
            if (n->token.type == TT_NOT) return DT_BOOL; // !x returns Bool
            // Unary minus returns Number
            return DT_NUMBER; 
        }

        case EXP_PAREN_EXT: {
            paren_node_ext* n = (paren_node_ext*)node;
            return get_node_type(n->inner);
        }

        default: return DT_NONE;
    }
}

ast_statement_node_ext* build_statement_list(ast_statement_node* current, semantic_context_t* ctx) {
    // 1. Konec seznamu
    if (current == NULL) {
        fprintf(stderr, "DEBUG LIST: Narazil jsem na NULL (konec seznamu).\n");
        return NULL;
    }

    // Výpis aktuálního stavu pointerů
    fprintf(stderr, "DEBUG LIST: Zpracovávám uzel typu %d (adresa %p). Jeho 'next' je %p.\n", 
            current->type, (void*)current, (void*)current->next);

    // 2. Pokus o vytvoření uzlu (transformace)
    ast_statement_node_ext* new_stmt = build_statement(current, ctx);
    
    if (new_stmt != NULL) {
        fprintf(stderr, "DEBUG LIST: Uzel typu %d vytvořen OK. Volám rekurzi pro další prvek...\n", current->type);
        
        // TADY SE DĚJE SPOJENÍ - rekurzivní volání pro zbytek seznamu
        new_stmt->next = build_statement_list(current->next, ctx);
        
        fprintf(stderr, "DEBUG LIST: Návrat z rekurze pro typ %d. Nastavil jsem next na %p.\n", 
                current->type, (void*)new_stmt->next);
        
        return new_stmt;
    } else {
        // 3. Uzel se nepodařilo vytvořit (např. neznámý typ), přeskočíme ho
        fprintf(stderr, "DEBUG LIST: build_statement vrátil NULL pro typ %d! Přeskakuji ho a jdu dál.\n", current->type);
        return build_statement_list(current->next, ctx);
    }
}

ast_statement_node_ext* build_statement(ast_statement_node* stmt, semantic_context_t* ctx) {
    if (!stmt) return NULL;

    switch (stmt->type) {
        case STA_CLASS: {
            class_node* old_cls = (class_node*)stmt;
            // Recursively process class interior
            ast_statement_node_ext* new_block = build_statement(old_cls->block, ctx);
            // Create class node
            return create_class_node_ext(old_cls->name_token, new_block);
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
            var_data.data_type = DT_NULL;

            if (current_scope_ptr) {
                symtable_insert(current_scope_ptr, name, var_data);
            }

            ST_data* stored_data = NULL;
            if (current_scope_ptr) {
                stored_data = symtable_search(*current_scope_ptr, name);
            }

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
            if (top_ptr) {
                new_block->symtab = *top_ptr; 
            }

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

                        data_type right_type = get_node_type(right_expr);
                            if (data && right_type != DT_NONE) {
                                data->data_type = right_type; 
                            }
                        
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
                if (current_scope_ptr && symtable_search(*current_scope_ptr, param_name)) {
                    fprintf(stderr, "Semantic Error (4): Duplicate parameter name '%s'.\n", param_name);
                    exit(SEM_REDECLARATION_VAR);
                }

                ST_data param_data;
                memset(&param_data, 0, sizeof(ST_data));
                param_data.item_type = ST_FUNCT_PARAM; 
                param_data.is_initialized = true;      
                param_data.data_type = DT_NULL;        

                if (current_scope_ptr) {
                    symtable_insert(current_scope_ptr, param_name, param_data);
                }
                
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

            ast_statement_node_ext* new_body = NULL;
            if (old_func->block != NULL) {
                new_body = build_statement(old_func->block, ctx);
            }

            symtable_t* top_ptr = scope_stack_top(&ctx->local_stack);
            
            function_node_ext* new_func_node = (function_node_ext*)create_function_node_ext(
                old_func->name_token, 
                new_params_head, 
                new_body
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
            char* func_name = safe_get_id(old_getter->name_token); // Use safe_get_id

            // Context - name of current function/getter
            const char* prev_func = ctx->current_func_name;
            ctx->current_func_name = func_name;

            // Create new scope for getter body
            symtable_t getter_scope;
            symtable_init(&getter_scope);
            scope_stack_push(&ctx->local_stack, getter_scope);

            // Getters have no parameters, skip parameter processing

            // Process body
            ast_statement_node_ext* new_body = NULL;
            if (old_getter->block != NULL) {
                new_body = build_statement(old_getter->block, ctx);
            }

            // Store reference to local symbol table (for generator)
            symtable_t* top_ptr = scope_stack_top(&ctx->local_stack);
            
            // Create node
            getter_node_ext* new_getter_node = (getter_node_ext*)create_getter_node_ext(
                old_getter->name_token, 
                new_body
            );
            
            // Find entry in global table (inserted by semantic_analyzer.c in 1st pass)
            new_getter_node->sym_entry = symtable_search(ctx->global_tab, func_name);
            
            if (top_ptr) new_getter_node->symtab = *top_ptr;

            // Clean up scope
            if (ctx->local_stack.top >= 0) ctx->local_stack.items[ctx->local_stack.top] = NULL;
            scope_stack_pop(&ctx->local_stack);

            ctx->current_func_name = prev_func;

            return (ast_statement_node_ext*)new_getter_node;
        }

        // --- Added: SETTER ---
        case STA_SETTER: {
            setter_node* old_setter = (setter_node*)stmt;
            char* func_name = safe_get_id(old_setter->name_token);

            const char* prev_func = ctx->current_func_name;
            ctx->current_func_name = func_name;

            symtable_t setter_scope;
            symtable_init(&setter_scope);
            scope_stack_push(&ctx->local_stack, setter_scope);

            // Process parameter (Setter always has exactly one parameter: "value")
            // In AST you have 'local_id_node* param', not a list.
            // We need to convert it to parameter list for extended node (or process it directly,
            // depending on how setter_node_ext is defined).
            
            // In ast_ext.h setter_node_ext has: "ast_param_node_ext* param;" (list or single?)
            // Create one parameter and insert into symbol table.
            
            ast_param_node_ext* new_param_node = NULL;
            
            if (old_setter->param) {
                char* param_name = safe_get_id(old_setter->param->token);
                
                symtable_t* current_scope_ptr = scope_stack_top(&ctx->local_stack);
                // Check for redefinition (theoretically setter doesn't have multiple parameters, but just in case)
                
                ST_data param_data;
                memset(&param_data, 0, sizeof(ST_data));
                param_data.item_type = ST_FUNCT_PARAM;
                param_data.is_initialized = true;
                param_data.data_type = DT_NULL;

                if (current_scope_ptr) {
                    symtable_insert(current_scope_ptr, param_name, param_data);
                }

                ST_data* stored = NULL;
                if (current_scope_ptr) {
                    stored = symtable_search(*current_scope_ptr, param_name);
                }

                local_id_node_ext* param_id = (local_id_node_ext*)create_local_id_node_ext(old_setter->param->token, stored);
                new_param_node = create_param_node_ext(param_id);
            }

            // Process body
            ast_statement_node_ext* new_body = NULL;
            if (old_setter->block != NULL) {
                new_body = build_statement(old_setter->block, ctx);
            }

            symtable_t* top_ptr = scope_stack_top(&ctx->local_stack);

            setter_node_ext* new_setter_node = (setter_node_ext*)create_setter_node_ext(
                old_setter->name_token, 
                new_param_node, 
                new_body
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
        // ... (EXP_LOCAL_ID remains the same) ...
        case EXP_LOCAL_ID: {
            // ... your original code for ID ...
            // (copy it here from before)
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

            // FIX: Ifj.write can have variable number of arguments (any > 0)
            if (strcmp(func_name, "Ifj.write") != 0) {
                if (arg_count != func_data->funct_info.param_count) {
                    fprintf(stderr, "Semantic Error (5): Function '%s' expects %d args, got %d.\n", 
                            func_name, func_data->funct_info.param_count, arg_count);
                    exit(SEM_WRONG_ARG_COUNT); 
                }
            }

            ast_argument_node_ext* new_args = build_arguments(old_call->args_head, ctx);

            // Small trick here: If it's a builtin function (ST_IFJ_FUNCT),
            // we might want to create an IFJ_CALL_EXT node instead of FUNC_CALL_EXT,
            // to make it easier for generator. But if generator expects FUNC_CALL, leave it.
            // For now keeping FUNC_CALL_EXT as you had.
            function_call_node_ext* new_call = (function_call_node_ext*)create_function_call_node_ext(NULL, new_args);
            new_call->sym_entry = func_data;
            new_call->id_node = (local_id_node_ext*)create_local_id_node_ext(old_call->id_node->token, NULL);

            return (ast_node_ext*)new_call;
        }

        case EXP_BINARY_OP: {
            binary_op_node* old_bin = (binary_op_node*)expr;

            ast_node_ext* left = build_expression(old_bin->left, ctx);
            ast_node_ext* right = build_expression(old_bin->right, ctx);

            // Get operand types using improved function
            data_type t1 = get_node_type(left);
            data_type t2 = get_node_type(right);

            // If we don't know one of the types (e.g., complex expression), cannot statically check everything.
            // But if we know both, we must check.
            if (t1 != DT_NONE && t2 != DT_NONE) {
                switch (old_bin->token.type) {
                    case TT_PLUS:
                        if (!((t1 == DT_NUMBER && t2 == DT_NUMBER) || (t1 == DT_STRING && t2 == DT_STRING))) {
                            fprintf(stderr, "Semantic Error (6): Invalid operands for '+' (Num+Num or Str+Str).\n");
                            exit(SEM_TYPE_MISMATCH);
                        }
                        break;
                    case TT_MINUS:
                    case TT_DIV:
                    case TT_MUL:
                        if (t1 != DT_NUMBER || t2 != DT_NUMBER) {
                            fprintf(stderr, "Semantic Error (6): Arithmetic operators require Number operands.\n");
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
                    
                    // --- ADDITION FOR BOOLTHEN ---
                    case TT_AND:
                    case TT_OR:
                        if (t1 != DT_BOOL || t2 != DT_BOOL) {
                            fprintf(stderr, "Semantic Error (6): Logical operators (&&, ||) require Bool operands.\n");
                            exit(SEM_TYPE_MISMATCH);
                        }
                        break;
                    
                    case TT_EQUAL:
                    case TT_NOT_EQUAL:
                        // == and != can compare anything, but types must match (or one is null)
                        // For static analysis: if types are different and neither is null -> warning or error?
                        // IFJ25 says: "If operands are of different type, result is always false."
                        // -> So this is NOT error 6, it's a valid expression (returns false).
                        break;

                    default: break;
                }
            }
            return create_binary_op_node_ext(old_bin->token, left, right);
        }
        
        // --- ADDITION FOR BOOLTHEN (UNARY NOT) ---
        case EXP_UNARY_OP: {
                unary_op_node* old_unary = (unary_op_node*)expr;
                ast_node_ext* operand = build_expression(old_unary->exp, ctx);
                
                data_type t = get_node_type(operand);

                // Type checking for negation !
                if (old_unary->token.type == TT_NOT) { // Assuming TT_NOT or '!'
                    if (t != DT_NONE && t != DT_BOOL) {
                        fprintf(stderr, "Semantic Error (6): Logical NOT (!) requires Bool operand.\n");
                        exit(SEM_TYPE_MISMATCH);
                    }
                }
                // Checking for unary minus -
                else if (old_unary->token.type == TT_MINUS) {
                    if (t != DT_NONE && t != DT_NUMBER) {
                        fprintf(stderr, "Semantic Error (6): Unary minus requires Number operand.\n");
                        exit(SEM_TYPE_MISMATCH);
                    }
                }
                
                return create_unary_op_node_ext(old_unary->token, operand);
        }

        // ... rest (NUMBER, STRING, NULL, BOOL) remains the same ...
        case EXP_NUMBER: return create_number_node_ext(((number_node*)expr)->token);
        case EXP_STRING: return create_string_node_ext(((string_node*)expr)->token);
        case EXP_NULL:   return create_null_node_ext(((null_node*)expr)->token);
        case EXP_BOOL:   return create_bool_node_ext(((bool_node*)expr)->token, ((bool_node*)expr)->value);
        

        case EXP_GLOBAL_ID: {
            global_id_node* old_glob = (global_id_node*)expr;
            char* name = safe_get_id(old_glob->token); 
            
            ST_data* data = symtable_search(ctx->global_tab, name);
            
            // Change: Reading non-existent global variable is not an error, returns null.
            // But we need to register it in the table so generator knows about it.
            if (!data) {
                fprintf(stderr, "Semantic Error (3): Undefined global variable '%s'.\n", name);
                exit(SEM_UNDEFINED_VAR);
            }
            
            return create_global_id_node_ext(old_glob->token, data);
        }

        // --- 2. Built-in functions (IFJ Call) ---
        case EXP_IFJ_CALL: {
            ifj_call_node* old_call = (ifj_call_node*)expr;
            char* func_name = safe_get_id(old_call->func_name_token);

            ST_data* func_data = symtable_search(ctx->global_tab, func_name);
            if (!func_data) {
                // Shouldn't happen due to init_builtins, but just in case
                fprintf(stderr, "Semantic Error (3): Undefined builtin function '%s'.\n", func_name);
                exit(SEM_UNDEFINED_FUNC);
            }

            // Check argument count
            int arg_count = 0;
            ast_argument_node* tmp = old_call->args_head;
            while(tmp) { arg_count++; tmp = tmp->next; }

            // Ifj.write has variable number of arguments, others we check
            if (strcmp(func_name, "Ifj.write") != 0) {
                if (arg_count != func_data->funct_info.param_count) {
                    fprintf(stderr, "Semantic Error (5): Builtin '%s' expects %d args, got %d.\n", 
                            func_name, func_data->funct_info.param_count, arg_count);
                    exit(SEM_WRONG_ARG_COUNT); 
                }
            }

            ast_argument_node_ext* new_args = build_arguments(old_call->args_head, ctx);
            
            // Create IFJ_CALL_EXT node and link data
            ast_node_ext* node = create_ifj_call_node_ext(old_call->func_name_token, new_args);
            ((ifj_call_node_ext*)node)->builtin_info = func_data;
            return node;
        }

        // --- 3. Types (e.g., 'is' operator) ---
        case EXP_TYPE: {
            type_node* old_type = (type_node*)expr;
            // Types (Num, String) are not in symbol table as variables, just pass token
            return create_type_node_ext(old_type->token, NULL);
        }
        default: return NULL;
    }
}