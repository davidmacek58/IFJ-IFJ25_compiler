
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: ast.c
*Autori: xschorj00 (Jan Schoř),
*/

#include <stdio.h>
#include <stdlib.h>

#include "ast.h"


// --- Exp functions ---

ast_node* create_number_node(token_t token) {
    number_node* node = malloc(sizeof(number_node));
    node->base.type = EXP_NUMBER;
    node->token = token;

    if (token.type == TT_HEX_UINT) {
        node->value = (double)strtoul(token.rt->str, NULL, 0);
    } else {
        node->value = strtod(token.rt->str, NULL);
    }

    

    return (ast_node*)node;
}

ast_node* create_unary_op_node(token_t token, ast_node* exp) {
    unary_op_node* node = malloc(sizeof(unary_op_node));
    node->base.type = EXP_UNARY_OP;
    node->token = token; // this stores the specific operation
    node->exp = exp;

    return (ast_node*)node; 
}

ast_node* create_binary_op_node(token_t token, ast_node* left, ast_node* right) {
    binary_op_node* node = malloc(sizeof(binary_op_node));
    node->base.type = EXP_BINARY_OP;
    node->token = token; // this stores the specific operation
    node->left = left;
    node->right = right;

    return (ast_node*)node; 
}

ast_node* create_local_id_node(token_t token) {
    local_id_node* node = malloc(sizeof(local_id_node));
    node->base.type = EXP_LOCAL_ID;
    node->token = token;

    return (ast_node*)node;
}

ast_node* create_bool_node(token_t token) {
    bool_node* node = malloc(sizeof(bool_node));
    node->base.type = EXP_BOOL;
    node->token = token;
    node->value = (token.type == TT_KW_TRUE);

    return (ast_node*)node;
}

ast_node* create_null_node(token_t token) {
    null_node* node = malloc(sizeof(null_node));
    node->base.type = EXP_NULL;
    node->token = token;
    return (ast_node*)node;
}

ast_node* create_type_node(token_t token) {
    type_node* node = malloc(sizeof(type_node));
    node->base.type = EXP_TYPE;
    node->token = token;
    return (ast_node*)node;
}


// --- Statement functions ---

ast_statement_node* create_program_node() {
    program_node* node = malloc(sizeof(program_node));
    node->base.type = STA_PROGRAM;
    node->base.next = NULL;
    node->start = NULL;

    return (ast_statement_node*)node;
}

ast_statement_node* create_assignment_node(local_id_node* id, ast_node* exp) {
    assignment_node* node = malloc(sizeof(assignment_node));
    node->base.type = STA_ASSIGNMENT;
    node->base.next = NULL;
    node->id_node = id;
    node->exp = exp;

    return (ast_statement_node*)node;
}

ast_statement_node* create_if_node(ast_node* cond, ast_statement_node* true_b, ast_statement_node* false_b) {
    if_node* node = malloc(sizeof(if_node));
    node->base.type = STA_IF;
    node->base.next = NULL;
    node->cond = cond;
    node->true_b = true_b;
    node->false_b = false_b;

    return (ast_statement_node*)node;
}

ast_statement_node* create_return_node(ast_node* exp) {
    return_node* node = malloc(sizeof(return_node));
    node->base.type = STA_RETURN;
    node->base.next = NULL;
    node->exp = exp;

    return (ast_statement_node*)node;
}

ast_statement_node* create_while_node(ast_node* cond, ast_statement_node* block) {
    while_node* node = malloc(sizeof(while_node));
    node->base.type = STA_WHILE;
    node->base.next = NULL;
    node->cond = cond;
    node->block = block;

    return (ast_statement_node*)node;
}

ast_statement_node* create_var_node(local_id_node* id) {
    var_node* node = malloc(sizeof(var_node));
    node->base.type = STA_VAR;
    node->base.next = NULL;
    node->id_node = id;

    return (ast_statement_node*)node;
}



// Free functions

void free_ast_statement(ast_statement_node* sta) {
    if (!sta) return;
    free_ast_statement(sta->next);

    switch (sta->type) {
        case STA_PROGRAM: {
            program_node* prog = (program_node*)sta;
            free_ast_statement(prog->start);
            break;
        }

        case STA_ASSIGNMENT: {
            assignment_node* assign = (assignment_node*)sta;
            free_ast_expression((ast_node*)assign->id_node);
            free_ast_expression(assign->exp);
            break;
        }

        case STA_IF: {
            if_node* if_n = (if_node*)sta;
            free_ast_expression(if_n->cond);
            free_ast_statement(if_n->true_b);
            free_ast_statement(if_n->false_b);
            break;
        }

        case STA_RETURN: {
            return_node* ret = (return_node*)sta;
            free_ast_expression(ret->exp);
            break;
        }

        case STA_WHILE: {
            while_node* while_n = (while_node*)sta;
            free_ast_expression(while_n->cond);
            free_ast_statement(while_n->block);
            break;
        }

        case STA_VAR: {
            var_node* var_n = (var_node*)sta;
            free_ast_expression((ast_node*)var_n->id_node);
            break;
        }
    }

    free(sta);
}


void free_ast_expression(ast_node* exp) {
    if (!exp) return;

    switch (exp->type) {

        case EXP_NUMBER: {
            number_node* num = (number_node*)exp;
            raw_token_dispose(num->token.rt);
            break;
        }

        case EXP_UNARY_OP: {
            unary_op_node* un_op = (unary_op_node*)exp;
            free_ast_expression(un_op->exp);
            raw_token_dispose(un_op->token.rt);
            break;
        }

        case EXP_BINARY_OP: {
            binary_op_node* bin_op = (binary_op_node*)exp;
            free_ast_expression(bin_op->left);
            free_ast_expression(bin_op->right);
            raw_token_dispose(bin_op->token.rt);
            break;
        }

        case EXP_LOCAL_ID: {
            local_id_node* id = (local_id_node*)exp;
            raw_token_dispose(id->token.rt);
            break;
        }

        case EXP_BOOL: {
            bool_node* bool_n = (bool_node*)exp;
            raw_token_dispose(bool_n->token.rt);
            break;
        }

        case EXP_NULL: {
            null_node* null_n = (null_node*)exp;
            raw_token_dispose(null_n->token.rt);
            break;
        }

        case EXP_TYPE: {
            type_node* type_n = (type_node*)exp;
            raw_token_dispose(type_n->token.rt);
            break;
        }
    }

    free(exp);
}


void print_ast_statement(ast_statement_node* sta, int level) {
    if (!sta) return;

    for (int i = 0; i < level; i++) printf("  "); // print formating

    switch (sta->type) {
        case STA_PROGRAM: {
            printf("Program:\n");
            print_ast_statement(((program_node*)sta)->start, level + 1);
            break;
        }

        case STA_ASSIGNMENT: {
            assignment_node* assign = (assignment_node*)sta;
            printf("Assignment (=):\n");
            print_ast_expression((ast_node*)assign->id_node, level + 1);
            print_ast_expression(assign->exp, level + 1);
            break;
        }

        case STA_IF: {
            if_node* if_n = (if_node*)sta;
            printf("IfStatement:\n");

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Condition:\n");
            print_ast_expression(if_n->cond, level + 2);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("True Branch:\n");
            print_ast_statement(if_n->true_b, level + 2);

            if (if_n->false_b != NULL) {
                for (int i = 0; i < level+1; i++) printf("  "); // print formating
                printf("Else Branch:\n");
                print_ast_statement(if_n->false_b, level + 2);
            }
            break;
        }

        case STA_RETURN: {
            return_node* ret = (return_node*)sta;
            printf("Return:\n");
            print_ast_expression(ret->exp, level + 1);
            break;
        }

        case STA_WHILE: {
            while_node* while_n = (while_node*)sta;
            printf("WhileStatement:\n");

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Condition:\n");
            print_ast_expression(while_n->cond, level + 2);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Block:\n");
            print_ast_statement(while_n->block, level + 2);
            break;
        }

        case STA_VAR: {
            var_node* var_n = (var_node*)sta;
            printf("VarDeclaration:\n");
            print_ast_expression((ast_node*)var_n->id_node, level + 1);
            break;
        }
    }
    
    print_ast_statement(sta->next, level);
}


void print_ast_expression(ast_node* exp, int level) {
    if (!exp) return;

    for (int i = 0; i < level; i++) printf("  "); // print formating

    switch (exp->type) {
        case EXP_NUMBER: {
            number_node* num = (number_node*)exp;
            printf("Number (%f)\n", num->value);
            break;
        }

        case EXP_UNARY_OP: {
            unary_op_node* un_op = (unary_op_node*)exp;
            printf("UnaryOp (%s)\n", un_op->token.rt->str);
            print_ast_expression(un_op->exp, level + 1);
            break;
        }

        case EXP_BINARY_OP: {
            binary_op_node* bin_op = (binary_op_node*)exp;
            printf("BinaryOp (%s)\n", bin_op->token.rt->str);
            print_ast_expression(bin_op->left, level+1);
            print_ast_expression(bin_op->right, level+1);
            break;
        }

        case EXP_LOCAL_ID: {
            local_id_node* id = (local_id_node*)exp;
            printf("LocalVar (%s)\n", id->token.rt->str);
            break;
        }

        case EXP_BOOL: {
            bool_node* bool_n = (bool_node*)exp;
            printf("Bool (%s)\n", bool_n->value ? "true" : "false");
            break;
        }

        case EXP_NULL: {
            printf("null\n");
            break;
        }

        case EXP_TYPE: {
            type_node* type_n = (type_node*)exp;
            printf("Type (%s)\n", type_n->token.rt->str);
            break;
        }
    }
}


