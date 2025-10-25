
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: ast.h
*Autori: xschorj00 (Jan Schoř),
*/

#ifndef AST_H
#define AST_H

// Includes
#include "token.h"
#include "scanner.h"

// Enum for all the nodes
typedef enum {
    ND_NUMBER,
    ND_BINARY_OP
} node_type;

// General node
typedef struct ast_node {
    node_type type;
} ast_node;


// Specific nodes
typedef struct number_node {
    ast_node base;
    token_t token;
    double value;
} number_node;

typedef struct binary_op_node {
    ast_node base;
    token_t token;
    ast_node* left;
    ast_node* right;
} binary_op_node;


// Node creation functions
ast_node* create_number_node(token_t token);
ast_node* create_binary_op_node(token_t token, ast_node* left, ast_node* right);

// Other functions
/**
 * @brief Frees the AST.
 * 
 * @param node Pointer to the root of AST.
 */
void free_ast(ast_node* node);
void print_ast(ast_node* node, int level);

#endif // AST_H
