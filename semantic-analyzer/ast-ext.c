
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: ast-ext.c
*Autori: xkolaca00 (Adam Koláček),
*/

#include <stdio.h>
#include <stdlib.h>

#include "ast-ext.h"

// --- Expression node creation functions ---

ast_node_ext* create_number_node_ext(token_t token)
{
    number_node_ext* node = malloc(sizeof(number_node_ext));
    node->base.type = EXP_NUMBER_EXT;
    node->token = token;

    if (token.type == TT_HEX_UINT) {
        node->value = (double)strtoul(token.rt->str, NULL, 0);
    } else {
        node->value = strtod(token.rt->str, NULL);
    }

    

    return (ast_node_ext*)node;
}

ast_node_ext* create_unary_op_node_ext(token_t token, ast_node_ext* operand) {
    unary_op_node_ext* node = malloc(sizeof(unary_op_node_ext));
    node->base.type = EXP_UNARY_OP_EXT;
    node->token = token;
    node->operand = operand;

    return (ast_node_ext*)node; 
}

ast_node_ext* create_binary_op_node_ext(token_t token, ast_node_ext* left, ast_node_ext* right) {
    binary_op_node_ext* node = malloc(sizeof(binary_op_node_ext));
    node->base.type = EXP_BINARY_OP_EXT;
    node->token = token; 
    node->left = left;
    node->right = right;

    return (ast_node_ext*)node; 
}

ast_node_ext* create_local_id_node_ext(token_t token) {
    local_id_node_ext* node = malloc(sizeof(local_id_node_ext));
    node->base.type = EXP_LOCAL_ID_EXT;
    node->token = token;

    return (ast_node_ext*)node;
}

ast_node_ext* create_bool_node_ext(token_t token, bool value) {
    bool_node_ext* node = malloc(sizeof(bool_node_ext));
    node->base.type = EXP_BOOL_EXT;
    node->token = token;
    node->value = (token.type == TT_KW_TRUE);

    return (ast_node_ext*)node;
}
//TODO
ast_node_ext* create_paren_node_ext(ast_node_ext* inner);

ast_node_ext* create_null_node_ext(token_t token) {
    null_node_ext* node = malloc(sizeof(null_node_ext));
    node->base.type = EXP_NULL_EXT;
    node->token = token;
    return (ast_node_ext*)node;
}
//TODO
ast_node_ext* create_type_node_ext(token_t token, ST_data* sym_entry) {
    
}
//TODO
ast_node_ext* create_param_node_ext(local_id_node_ext* id);


// --- Statement node creation functions ---
ast_statement_node_ext* create_program_node_ext() {
    program_node_ext* node = malloc(sizeof(program_node_ext));
    node->base.type = STA_PROGRAM_EXT;
    node->base.next = NULL;
    node->start = NULL;

    return (ast_statement_node_ext*)node;
}

//TODO
ast_statement_node_ext* create_if_node_ext(ast_node_ext* cond, ast_statement_node_ext* true_b, ast_statement_node_ext* false_b) {

}

ast_statement_node_ext* create_return_node_ext(ast_node_ext* exp) {
    return_node_ext* node = malloc(sizeof(return_node_ext));
    node->base.type = STA_RETURN_EXT;
    node->base.next = NULL;
    node->exp = exp;

    return (ast_statement_node_ext*)node;
}
//TODO
ast_statement_node_ext* create_block_oneline_node_ext(ast_node_ext* expr) {

}

//TODO
ast_statement_node_ext* create_while_node_ext(ast_node_ext* cond, ast_statement_node_ext* block) {

}
//TODO
ast_statement_node_ext* create_var_node_ext(local_id_node_ext* id_node, type_node_ext* type) {

}
//TODO
ast_statement_node_ext* create_function_node_ext(token_t name_token, ast_param_node_ext* params, ast_statement_node_ext* block) {

}
//TODO
ast_statement_node_ext* create_getter_node_ext(token_t name_token, ast_statement_node_ext* block) {

}
//TODO
ast_statement_node_ext* create_setter_node_ext(token_t name_token, ast_param_node_ext* param, ast_statement_node_ext* block) {

}

// --- AST free functions ---
void free_ast_expression_ext(ast_node_ext* exp) {
    if (!exp) return;

    switch (exp->type) {

        case EXP_NUMBER_EXT: {
            number_node_ext* num = (number_node_ext*)exp;
            raw_token_dispose(num->token.rt);
            break;
        }

        case EXP_UNARY_OP_EXT: {
            unary_op_node_ext* un_op = (unary_op_node_ext*)exp;
            free_ast_expression(un_op->operand);
            raw_token_dispose(un_op->token.rt);
            break;
        }

        case EXP_BINARY_OP_EXT: {
            binary_op_node_ext* bin_op = (binary_op_node_ext*)exp;
            free_ast_expression(bin_op->left);
            free_ast_expression(bin_op->right);
            raw_token_dispose(bin_op->token.rt);
            break;
        }

        case EXP_LOCAL_ID_EXT: {
            local_id_node_ext* id = (local_id_node_ext*)exp;
            raw_token_dispose(id->token.rt);
            break;
        }

        case EXP_BOOL_EXT: {
            bool_node_ext* bool_n = (bool_node_ext*)exp;
            raw_token_dispose(bool_n->token.rt);
            break;
        }

        case EXP_NULL_EXT: {
            null_node_ext* null_n = (null_node_ext*)exp;
            raw_token_dispose(null_n->token.rt);
            break;
        }

        case EXP_TYPE_EXT: {
            type_node_ext* type_n = (type_node_ext*)exp;
            raw_token_dispose(type_n->token.rt);
            break;
        }
    }

    free(exp);
}

void free_ast_statement_ext(ast_statement_node_ext* sta) {
    if (!sta) return;
    free_ast_statement(sta->next);

    switch (sta->type) {
        case STA_PROGRAM_EXT: {
            program_node_ext* prog = (program_node_ext*)sta;
            free_ast_statement(prog->start);
            break;
        }

        case STA_IF_EXT: {
            if_node_ext* if_n = (if_node_ext*)sta;
            free_ast_expression(if_n->cond);
            free_ast_statement(if_n->true_b);
            free_ast_statement(if_n->false_b);
            break;
        }

        case STA_RETURN_EXT: {
            return_node_ext* ret = (return_node_ext*)sta;
            free_ast_expression(ret->exp);
            break;
        }

        case STA_WHILE_EXT: {
            while_node_ext* while_n = (while_node_ext*)sta;
            free_ast_expression(while_n->cond);
            free_ast_statement(while_n->block);
            break;
        }

        case STA_VAR_EXT: {
            var_decl_node_ext* var_n = (var_decl_node_ext*)sta;
            free_ast_expression((ast_node_ext*)var_n->id_node);
            break;
        }
    }

    free(sta);
}

// --- AST print functions ---
//TODO
void print_ast_expression_ext(ast_node_ext* exp, int level) {
    if (!exp) return;

    for (int i = 0; i < level; i++) printf("  "); // print formating

    switch (exp->type) {
        case EXP_NUMBER_EXT: {
            number_node_ext* num = (number_node_ext*)exp;
            printf("Number (%f)\n", num->value);
            break;
        }

        case EXP_UNARY_OP_EXT: {
            unary_op_node_ext* un_op = (unary_op_node_ext*)exp;
            printf("UnaryOp (%s)\n", un_op->token.rt->str);
            print_ast_expression(un_op->operand, level + 1);
            break;
        }

        case EXP_BINARY_OP_EXT: {
            binary_op_node_ext* bin_op = (binary_op_node_ext*)exp;
            printf("BinaryOp (%s)\n", bin_op->token.rt->str);
            print_ast_expression(bin_op->left, level+1);
            print_ast_expression(bin_op->right, level+1);
            break;
        }

        case EXP_LOCAL_ID_EXT: {
            local_id_node_ext* id = (local_id_node_ext*)exp;
            printf("LocalVar (%s)\n", id->token.rt->str);
            break;
        }

        case EXP_BOOL_EXT: {
            bool_node_ext* bool_n = (bool_node_ext*)exp;
            printf("Bool (%s)\n", bool_n->value ? "true" : "false");
            break;
        }

        case EXP_NULL_EXT: {
            printf("null\n");
            break;
        }

        case EXP_TYPE_EXT: {
            type_node_ext* type_n = (type_node_ext*)exp;
            printf("Type (%s)\n", type_n->token.rt->str);
            break;
        }
    }
}
//TODO
void print_ast_statement_ext(ast_statement_node_ext* sta, int level) {
    if (!sta) return;

    for (int i = 0; i < level; i++) printf("  "); // print formating

    switch (sta->type) {
        case STA_PROGRAM_EXT: {
            printf("Program:\n");
            print_ast_statement(((program_node_ext*)sta)->start, level + 1);
            break;
        }

        case STA_IF_EXT: {
            if_node_ext* if_n = (if_node_ext*)sta;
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

        case STA_RETURN_EXT: {
            return_node_ext* ret = (return_node_ext*)sta;
            printf("Return:\n");
            print_ast_expression(ret->exp, level + 1);
            break;
        }

        case STA_WHILE_EXT: {
            while_node_ext* while_n = (while_node_ext*)sta;
            printf("WhileStatement:\n");

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Condition:\n");
            print_ast_expression(while_n->cond, level + 2);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Block:\n");
            print_ast_statement(while_n->block, level + 2);
            break;
        }

        case STA_VAR_EXT: {
            var_decl_node_ext* var_n = (var_decl_node_ext*)sta;
            printf("VarDeclaration:\n");
            print_ast_expression((ast_node_ext*)var_n->id_node, level + 1);
            break;
        }
    }
    
    print_ast_statement(sta->next, level);
}
