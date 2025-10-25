
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: ast.c
*Autori: xschorj00 (Jan Schoř),
*/

#include <stdio.h>
#include <stdlib.h>

#include "ast.h"


ast_node* create_number_node(token_t token) {
    number_node* node = malloc(sizeof(number_node));
    node->base.type = ND_NUMBER;
    node->token = token;
    node->value = strtod(token.rt->str, NULL);

    return (ast_node*)node;
}

ast_node* create_binary_op_node(token_t token, ast_node* left, ast_node* right) {
    binary_op_node* node = malloc(sizeof(binary_op_node));
    node->base.type = ND_BINARY_OP;
    node->token = token; // this stores the specific operation
    node->left = left;
    node->right = right;

    return (ast_node*)node; 
}

void free_ast(ast_node* node) {
    if (!node) return;

    switch (node->type) {
        case ND_BINARY_OP: {
            binary_op_node* bin_op = (binary_op_node*)node;
            free_ast(bin_op->left);
            free_ast(bin_op->right);
            raw_token_dispose(bin_op->token.rt);
            break;
        }

        case ND_NUMBER: {
            number_node* num = (number_node*)node;
            raw_token_dispose(num->token.rt);
            break;
        }
    }

    free(node);
}

/**
 * @brief Prints the AST structure in readable format
 * 
 * Recursivelly goes through entire tree and prints the structure with indent.
 * 
 * @param node Pointer to the root of AST
 * @param level Level of the tree. (should be 0 with root)
 */
void print_ast(ast_node* node, int level) {
    if (!node) return;

    for (int i = 0; i < level; i++) printf("  "); // print format

    switch (node->type) {
        case ND_BINARY_OP: {
            binary_op_node* bin_op = (binary_op_node*)node;
            printf("BinaryOp (%s)\n", bin_op->token.rt->str);
            print_ast(bin_op->left, level+1);
            print_ast(bin_op->right, level+1);
            break;
        }

        case ND_NUMBER: {
            number_node* num = (number_node*)node;
            printf("Number (%f)\n", num->value);
            break;
        }
    }
}
