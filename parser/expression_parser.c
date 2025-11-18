
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: expression_parser.c
*Autori: xschorj00 (Jan Schoř),
*/

#include "expression_parser.h"
#include "parser_stack.h"
#include "ast.h"
#include "parser.h"

#include <stdio.h>
#include <stdbool.h>

static precedence get_precedence(token_type type) {
    switch (type) {
        case TT_ASSIGN:
            return PR_ASSIGN;
        case TT_OR:
            return PR_OR;
        case TT_AND:
            return PR_AND;
        case TT_EQUAL:
        case TT_NOT_EQUAL:
        case TT_KW_is: // TODO: for semantics - should check for right operand on right
            return PR_EQ;
        case TT_LESSER:
        case TT_GREATER:
        case TT_LESSER_EQ:
        case TT_GREATER_EQ:
            return PR_COMPARE;
        case TT_PLUS:
        case TT_MINUS:
            return PR_ADD;
        case TT_MUL:
        case TT_DIV:
            return PR_MUL;
        case TT_NOT:
            return PR_UNARY;
        case TT_LPAR:
            return PR_PAR;
        default:
            return PR_NONE;
    }
}

static bool is_unary(token_t* token) {
    return token->type == TT_NOT;
}

static bool is_end(parser* p) {
    token_type type = p->curr_token.type;

    switch (type) {
        case TT_EOL:
        case TT_END_OF_FILE:
        case TT_R_CURLY_BR:
            return true;
        default:
            return false; 
    }
}

static int reduce_stack(stack* exp_stack, stack* op_stack) {
    token_t* op_token = (token_t*)stack_pop(op_stack);
    if (!op_token) return false;

    if (is_unary(op_token)) {
        ast_node* un_exp = (ast_node*)stack_pop(exp_stack);
        if (!un_exp) {
            raw_token_dispose(op_token->rt);
            free(op_token);
            return 1;
        }

        ast_node* new_exp = create_unary_op_node(*op_token, un_exp);
        if (!new_exp) {
            raw_token_dispose(op_token->rt);
            free(op_token);
            return 2;
        }
        stack_push(exp_stack, new_exp);

    } else {
        ast_node* right = (ast_node*)stack_pop(exp_stack);
        ast_node* left = (ast_node*)stack_pop(exp_stack);
        if (!left || !right) {
            raw_token_dispose(op_token->rt);
            free(op_token);
            return 1;
        }

        ast_node* new_exp = create_binary_op_node(*op_token, left, right);
        if (!new_exp) {
            raw_token_dispose(op_token->rt);
            free(op_token);
            return 2;
        }
        stack_push(exp_stack, new_exp);
    }

    free(op_token);
    return 0;
}

static void free_on_fail(stack* exp_stack, stack* op_stack, ast_node* result) {
    while (!stack_is_empty(exp_stack)) {
        free_ast_expression(stack_pop(exp_stack));
    }

    while (!stack_is_empty(op_stack)) {
        token_t* op_token = (token_t*)stack_pop(op_stack); // ?
        raw_token_dispose(op_token->rt);
        free(op_token);
        //free(stack_pop(op_stack));
    }

    free_ast_expression(result);

    stack_dispose(exp_stack);
    stack_dispose(op_stack);
}

static ast_argument_node* parse_argument_list(parser* p) {
    process_token(p, TT_LPAR);

    ast_argument_node* head = NULL;
    ast_argument_node* current = NULL;

    if (p->curr_token.type == TT_RPAR) {
        next_token(p);
        return NULL;
    }

    while (true) {
        ast_node* arg_exp = parse_expression(p, LOC_ARGUMENT);
        if (p->parser_err_code) {
            free_argument_list(head);
            return NULL;
        }

        ast_argument_node* new_arg = create_argument_node(arg_exp);
        if (!new_arg) {
            free_argument_list(head);
            return malloc_error(p);
        }

        if (head == NULL) {
            head = current = new_arg;
        } else {
            current->next = new_arg;
            current = new_arg;
        }

        if (p->curr_token.type == TT_COMMA) {
            next_token(p);

            if (p->curr_token.type == TT_RPAR) {
                syntax_error(p, "Unexpected comma in argument list");
                free_argument_list(head);
                return NULL;
            }

            continue;
        } else if (p->curr_token.type == TT_RPAR) {
            break;
        } else {
            syntax_error(p, "Expected ',' or ')' after function argument");
            free_argument_list(head);
            return NULL;
        }
    }
    process_token(p, TT_RPAR);

    return head;
}

ast_node* parse_expression(parser* p, expression_location loc) {
    stack* op_stack = stack_create();
    if (!op_stack) return malloc_error(p);

    stack* exp_stack = stack_create();
    if (!op_stack) {
        stack_dispose(op_stack);
        return malloc_error(p);
    }

    ast_node* result = NULL;
    int paren_depth = 0;

    while (!is_end(p)) {
        token_t curr_token = p->curr_token;

        if (paren_depth == 0) {
            if (loc == LOC_CONDITION && curr_token.type == TT_RPAR) {
                break;
            } else if (loc == LOC_ARGUMENT && (curr_token.type == TT_RPAR || curr_token.type == TT_COMMA)) {
                break;
            }
        }

        // Single value (number, id...)
        if (curr_token.type == TT_UINT || curr_token.type == TT_HEX_UINT ||
            curr_token.type == TT_FLOAT || curr_token.type == TT_KW_TRUE ||
            curr_token.type == TT_KW_FALSE || curr_token.type == TT_KW_null ||
            curr_token.type == TT_KW_Null || curr_token.type == TT_KW_Num ||
            curr_token.type == TT_KW_String || curr_token.type == TT_KW_Bool ||
            curr_token.type == TT_GLOBAL_ID || curr_token.type == TT_STRING ||
            curr_token.type == TT_MULTI_LINE_STRING
        ) {
            ast_node* new_node = NULL;
            

            if (curr_token.type == TT_UINT || curr_token.type == TT_FLOAT || curr_token.type == TT_HEX_UINT) {
                new_node = create_number_node(curr_token);
            } else if (curr_token.type == TT_KW_TRUE || curr_token.type == TT_KW_FALSE) {
                new_node = create_bool_node(curr_token);
            } else if (curr_token.type == TT_KW_null) {
                new_node = create_null_node(curr_token);
            } else if (curr_token.type == TT_GLOBAL_ID) {
                new_node = create_global_id_node(curr_token);
            } else if (curr_token.type == TT_STRING || curr_token.type == TT_MULTI_LINE_STRING) {
                new_node = create_string_node(curr_token);
            } else {
                new_node = create_type_node(curr_token);
            }

            if (!new_node) {
                free_on_fail(exp_stack, op_stack, NULL);
                return malloc_error(p);
            }

            p->curr_token.rt = NULL;

            stack_push(exp_stack, new_node);
            next_token(p);

        // local id or func
        } else if (curr_token.type == TT_LOCAL_ID) {
            token_t id_token = p->curr_token;
            p->curr_token.rt = NULL;
            local_id_node* id_node = (local_id_node*)create_local_id_node(id_token);
            if (!id_node) {
                raw_token_dispose(id_token.rt);
                free_on_fail(exp_stack, op_stack, NULL);
                return malloc_error(p);
            }

            next_token(p);

            if (p->curr_token.type == TT_LPAR) {
                ast_argument_node* args = parse_argument_list(p);
                if (!args && p->parser_err_code) {
                    free_ast_expression((ast_node*)id_node);
                    free_on_fail(exp_stack, op_stack, NULL);
                    return malloc_error(p);
                }

                ast_node* call_node = create_function_call_node(id_node, args);
                if (!call_node) {
                    free_ast_expression((ast_node*)id_node);
                    free_argument_list(args);
                    free_on_fail(exp_stack, op_stack, NULL);
                    return malloc_error(p);
                }
                stack_push(exp_stack, call_node);

            } else {
                stack_push(exp_stack, (ast_node*)id_node);
            }

        // ifj func
        } else if (curr_token.type == TT_KW_Ifj) {
            next_token(p);

            if (p->curr_token.type != TT_DOT) {
                syntax_error(p, "Expected '.' after 'Ifj'");
                free_on_fail(exp_stack, op_stack, NULL);
                return NULL;
            }

            next_token(p);

            if (p->curr_token.type != TT_LOCAL_ID) {
                syntax_error(p, "Expected Ifj function name");
                free_on_fail(exp_stack, op_stack, NULL);
                return NULL;
            }

            token_t func_name_token = p->curr_token;
            p->curr_token.rt = NULL;
            next_token(p);

            ast_argument_node* args = parse_argument_list(p);
            if (!args && p->parser_err_code) {
                raw_token_dispose(func_name_token.rt);
                free_on_fail(exp_stack, op_stack, NULL);
                return malloc_error(p);
            }

            if (p->parser_err_code) {
                raw_token_dispose(func_name_token.rt);
                free_argument_list(args);
                free_on_fail(exp_stack, op_stack, NULL);
                return NULL;
            }

            ast_node* call_node = create_ifj_call_node(func_name_token, args);
            if (!call_node) {
                raw_token_dispose(func_name_token.rt);
                free_argument_list(args);
                free_on_fail(exp_stack, op_stack, NULL);
                return malloc_error(p);
            }
            stack_push(exp_stack, call_node);

        // Left par
        } else if (curr_token.type == TT_LPAR) {
            token_t* op_copy = malloc(sizeof(token_t));
            if (!op_copy) {
                free_on_fail(exp_stack, op_stack, NULL);
                return malloc_error(p);
            }
            *op_copy = curr_token;
            op_copy->rt = NULL;

            p->curr_token.rt = NULL;

            stack_push(op_stack, op_copy);
            paren_depth++;
            next_token(p);

        // Right par
        } else if (curr_token.type == TT_RPAR) {

            if (paren_depth == 0) {
                syntax_error(p, "Found ')' without '('");
                free_on_fail(exp_stack, op_stack, NULL);
                return NULL;
            }
            paren_depth--;

            while (!stack_is_empty(op_stack) && ((token_t*)stack_top(op_stack))->type != TT_LPAR) {
                int err_ret = reduce_stack(exp_stack, op_stack);
                if (err_ret == 1) {
                    syntax_error(p, "Invalid expression inside parentheses"); //! ERR
                    free_on_fail(exp_stack, op_stack, NULL);
                    return NULL;
                } else if (err_ret == 2) {
                    free_on_fail(exp_stack, op_stack, NULL);
                    return malloc_error(p);
                }
            }

            if (stack_is_empty(op_stack)) {
                syntax_error(p, "Found ')' without '('"); //! ERR
                free_on_fail(exp_stack, op_stack, NULL);
                return NULL;
            }

            token_t* lpar_token = (token_t*)stack_pop(op_stack); //?
            raw_token_dispose(lpar_token->rt);
            free(lpar_token);
            //free(stack_pop(op_stack));
            next_token(p);

        // Ops
        } else {
            precedence new_prec = get_precedence(curr_token.type);

            if (new_prec == PR_NONE) {
                raw_token_dispose(p->curr_token.rt);
                p->curr_token.rt = NULL;

                syntax_error(p, "Unknown token in expression"); // !ERR
                free_on_fail(exp_stack, op_stack, NULL);
                return NULL;
            }


            while (!stack_is_empty(op_stack)) {
                precedence top_prec = get_precedence(((token_t*)stack_top(op_stack))->type);

                if (top_prec < new_prec || (top_prec == new_prec && new_prec == PR_ASSIGN)) break;
                
                int err_ret = reduce_stack(exp_stack, op_stack);
                if (err_ret == 1) {
                    syntax_error(p, "Invalid expression, missing operand for operator"); //! ERR
                    free_on_fail(exp_stack, op_stack, NULL);
                    return NULL;
                } else if (err_ret == 2) {
                    free_on_fail(exp_stack, op_stack, NULL);
                    return malloc_error(p);
                }

            }

            token_t* op_copy = malloc(sizeof(token_t));
            if (!op_copy) {
                free_on_fail(exp_stack, op_stack, NULL);
                return malloc_error(p);
            }
            *op_copy = curr_token;
            p->curr_token.rt = NULL;
            stack_push(op_stack, op_copy);
            next_token(p);
        }
    }

    while (!stack_is_empty(op_stack)) {
        if (((token_t*)stack_top(op_stack))->type == TT_LPAR) {
            syntax_error(p, "Missing ')' at the end of expression"); //! ERR
            free_on_fail(exp_stack, op_stack, NULL);
            return NULL;
        }

        int err_ret = reduce_stack(exp_stack, op_stack);
        if (err_ret == 1) {
            syntax_error(p, "Operator at the end missing operand"); //! ERR
            free_on_fail(exp_stack, op_stack, NULL);
            return NULL;
        } else if (err_ret == 2) {
            free_on_fail(exp_stack, op_stack, NULL);
            return malloc_error(p);
        }
    }

    result = (ast_node*)stack_pop(exp_stack);

    if (result == NULL || !stack_is_empty(exp_stack)) {
        syntax_error(p, "Invalid expression, no expression or missing operator"); //! ERR
        free_on_fail(exp_stack, op_stack, result);
        return NULL;
    }

    stack_dispose(op_stack);
    stack_dispose(exp_stack);

    return result;
}

