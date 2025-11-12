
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

static bool is_end(parser* p, bool is_terminating_paren) {
    token_type type = p->curr_token.type;

    if (is_terminating_paren && type == TT_RPAR) {
        return true;
    }

    switch (type) {
        case TT_EOL:
        case TT_END_OF_FILE:
        case TT_R_CURLY_BR:
            return true;
        default:
            return false; 
    }
}

static bool reduce_stack(stack* exp_stack, stack* op_stack) {
    token_t* op_token = (token_t*)stack_pop(op_stack);
    if (!op_token) return false;

    if (is_unary(op_token)) {
        ast_node* un_exp = (ast_node*)stack_pop(exp_stack);
        if (!un_exp) {
            free(op_token);
            return false;
        }

        ast_node* new_exp = create_unary_op_node(*op_token, un_exp);
        stack_push(exp_stack, new_exp);

    } else {
        ast_node* right = (ast_node*)stack_pop(exp_stack);
        ast_node* left = (ast_node*)stack_pop(exp_stack);
        if (!left || !right) {
            free(op_token);
            return false;
        }

        ast_node* new_exp = create_binary_op_node(*op_token, left, right);
        stack_push(exp_stack, new_exp);
    }

    free(op_token);
    return true;
}

static void free_on_fail(parser* p, stack* exp_stack, stack* op_stack, ast_node* result) {
    p->error_flag = 1;
    while (!stack_is_empty(exp_stack)) {
        free_ast_expression(stack_pop(exp_stack));
    }

    while (!stack_is_empty(op_stack)) {
        free(stack_pop(op_stack));
    }

    free_ast_expression(result);

    stack_dispose(exp_stack);
    stack_dispose(op_stack);
}

ast_node* parse_expression(parser* p, bool is_terminating_paren) {
    stack* op_stack = stack_create();
    stack* exp_stack = stack_create();

    if (!op_stack) {
        syntax_error(p, "Error making stack\n"); //! ERR
        return NULL;
    }
    if (!exp_stack) {
        syntax_error(p, "Error making stack\n"); //! ERR
        stack_dispose(op_stack);
        return NULL;
    }

    ast_node* result = NULL;

    while (!is_end(p, is_terminating_paren)) {
        token_t curr_token = p->curr_token;

        // Single value (number, id...)
        if (curr_token.type == TT_UINT || curr_token.type == TT_LOCAL_ID ||
            curr_token.type == TT_FLOAT || curr_token.type == TT_KW_TRUE ||
            curr_token.type == TT_KW_FALSE || curr_token.type == TT_KW_null ||
            curr_token.type == TT_KW_Null || curr_token.type == TT_KW_Num ||
            curr_token.type == TT_KW_String || curr_token.type == TT_HEX_UINT) {
            ast_node* new_node = NULL;
            p->curr_token.rt = NULL;

            if (curr_token.type == TT_UINT || curr_token.type == TT_FLOAT || curr_token.type == TT_HEX_UINT) {
                new_node = create_number_node(curr_token);
            } else if (curr_token.type == TT_LOCAL_ID) {
                new_node = create_local_id_node(curr_token);
            } else if (curr_token.type == TT_KW_TRUE || curr_token.type == TT_KW_FALSE) {
                new_node = create_bool_node(curr_token);
            } else if (curr_token.type == TT_KW_null) {
                new_node = create_null_node(curr_token);
            } else {
                new_node = create_type_node(curr_token);
            }

            stack_push(exp_stack, new_node);
            next_token(p);

        // Left par
        } else if (curr_token.type == TT_LPAR) {
            token_t* op_copy = malloc(sizeof(token_t));
            *op_copy = curr_token;

            stack_push(op_stack, op_copy);
            next_token(p);

        // Right par
        } else if (curr_token.type == TT_RPAR) {
            while (!stack_is_empty(op_stack) && ((token_t*)stack_top(op_stack))->type != TT_LPAR) {
                if (!reduce_stack(exp_stack, op_stack)) {
                    syntax_error(p, "Invalid expression inside parentheses"); //! ERR
                    free_on_fail(p, op_stack, exp_stack, NULL);
                    return NULL;
                }
            }

            if (stack_is_empty(op_stack)) {
                syntax_error(p, "Found ')' without '('"); //! ERR
                free_on_fail(p, op_stack, exp_stack, NULL);
                return NULL;
            }

            free(stack_pop(op_stack));
            next_token(p);

        // Ops
        } else {
            precedence new_prec = get_precedence(curr_token.type);

            if (new_prec == PR_NONE) {
                syntax_error(p, "Unknown token in expression"); // !ERR
                free_on_fail(p, op_stack, exp_stack, NULL);
                return NULL;
            }

            while (!stack_is_empty(op_stack) && get_precedence(((token_t*)stack_top(op_stack))->type) >= new_prec) {
                if (!reduce_stack(exp_stack, op_stack)) {
                    syntax_error(p, "Invalid expression, missing operand for operator"); //! ERR
                    free_on_fail(p, op_stack, exp_stack, NULL);
                    return NULL;
                }
            }

            token_t* op_copy = malloc(sizeof(token_t));
            *op_copy = curr_token;
            p->curr_token.rt = NULL;
            stack_push(op_stack, op_copy);
            next_token(p);
        }
    }

    while (!stack_is_empty(op_stack)) {
        if (((token_t*)stack_top(op_stack))->type == TT_LPAR) {
            syntax_error(p, "Missing ')' at the end of expression"); //! ERR
            free_on_fail(p, op_stack, exp_stack, NULL);
            return NULL;
        }

        if (!reduce_stack(exp_stack, op_stack)) {
            syntax_error(p, "Operator at the end missing operand"); //! ERR
            free_on_fail(p, op_stack, exp_stack, NULL);
            return NULL;
        }
    }

    result = (ast_node*)stack_pop(exp_stack);

    if (result == NULL || !stack_is_empty(exp_stack)) {
        syntax_error(p, "Invalid expression, no expression or missing operator"); //! ERR
        free_on_fail(p, op_stack, exp_stack, result);
        return NULL;
    }

    stack_dispose(op_stack);
    stack_dispose(exp_stack);

    return result;
}

