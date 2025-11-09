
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

#include <stdbool.h>

// Enum for all the expression nodes
typedef enum {
    EXP_NUMBER,
    EXP_UNARY_OP,
    EXP_BINARY_OP,
    EXP_LOCAL_ID,
    EXP_BOOL
} exp_node_type;


// Enum for all the statement nodes
typedef enum {
    STA_PROGRAM,
    STA_ASSIGNMENT,
    STA_IF,
    STA_RETURN
} sta_node_type;

// General node
typedef struct ast_node {
    exp_node_type type;
} ast_node;

// Node for statements
typedef struct ast_statement_node {
    sta_node_type type;
    struct ast_statement_node* next;
} ast_statement_node;


// --- Expression nodes ---

// Constant number nodes
typedef struct number_node {
    ast_node base;
    token_t token;
    double value;
} number_node;

// Unary op nodes
typedef struct unary_op_node {
    ast_node base;
    token_t token;
    ast_node* exp;
} unary_op_node;

// Binary op nodes
typedef struct binary_op_node {
    ast_node base;
    token_t token;
    ast_node* left;
    ast_node* right;
} binary_op_node;

// Local id nodes
typedef struct local_id_node {
    ast_node base;
    token_t token;
} local_id_node;

typedef struct bool_node {
    ast_node base;
    token_t token;
    bool value;
} bool_node;


// --- Statement nodes ---

// Main (program) node
typedef struct program_node {
    ast_statement_node base;
    ast_statement_node* start;
} program_node;

// assignment node
typedef struct assignment_node {
    ast_statement_node base;
    local_id_node* id_node;
    ast_node* exp;
} assignment_node;

typedef struct if_node {
    ast_statement_node base;
    ast_node* cond;
    ast_statement_node* true_b;
    ast_statement_node* false_b;
} if_node;

typedef struct return_node {
    ast_statement_node base;
    ast_node* exp;
} return_node;



// Node creation functions
ast_node* create_number_node(token_t token);
ast_node* create_unary_op_node(token_t token, ast_node* exp);
ast_node* create_binary_op_node(token_t token, ast_node* left, ast_node* right);
ast_node* create_local_id_node(token_t token);
ast_node* create_bool_node(token_t token);

// Expression functions
ast_statement_node* create_program_node();
ast_statement_node* create_assignment_node(local_id_node* id, ast_node* exp);
ast_statement_node* create_if_node(ast_node* cond, ast_statement_node* true_b, ast_statement_node* false_b);
ast_statement_node* create_return_node(ast_node* exp);


// Other functions
/**
 * @brief Frees the AST.
 * 
 * @param node Pointer to the root of AST.
 */



/**
 * @brief Prints the AST structure in readable format
 * 
 * Recursivelly goes through entire tree and prints the structure with indent.
 * 
 * @param node Pointer to the root of AST
 * @param level Level of the tree. (should be 0 with root)
 */


void free_ast_statement(ast_statement_node* sta);
void free_ast_expression(ast_node* exp);
void print_ast_statement(ast_statement_node* sta, int level);
void print_ast_expression(ast_node* exp, int level);

#endif // AST_H
