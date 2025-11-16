
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: ast.h
*Autori: xschorj00 (Jan Schoř),
*/


/*
* Missing tokens:
* TT_KW_Ifj - partly in progress
* TT_KW_import - in progress
* TT_KW_for - in progress
* TT_IFJ_FUNCTION ?? no token
*
* TODO
* Import line as first line - in progress
* class Program on start
* {} on different line than statement
* blocks support
* class mandatory
* inner function declaration prohibited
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
    EXP_GLOBAL_ID,
    EXP_BOOL,
    EXP_NULL,
    EXP_TYPE,
    EXP_FUNC_CALL,
    EXP_STRING,
    EXP_IFJ_CALL
} exp_node_type;


// Enum for all the statement nodes
typedef enum {
    STA_PROGRAM,
    STA_IF,
    STA_RETURN,
    STA_WHILE,
    STA_VAR,
    STA_CLASS,
    STA_FUNC,
    STA_GETTER,
    STA_SETTER,
    STA_EXPRESSION_STATEMENT,
    STA_BLOCK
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

typedef struct global_id_node {
    ast_node base;
    token_t token;
} global_id_node;

typedef struct bool_node {
    ast_node base;
    token_t token;
    bool value;
} bool_node;

typedef struct null_node {
    ast_node base;
    token_t token;
} null_node;

typedef struct type_node {
    ast_node base;
    token_t token;
} type_node;

typedef struct string_node {
    ast_node base;
    token_t token;
} string_node;


// --- Statement nodes ---

// Main (program) node
typedef struct program_node {
    ast_statement_node base;
    ast_statement_node* start;
} program_node;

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

typedef struct while_node {
    ast_statement_node base;
    ast_node* cond;
    ast_statement_node* block;
} while_node;

typedef struct var_node {
    ast_statement_node base;
    local_id_node* id_node;
} var_node;

typedef struct class_node {
    ast_statement_node base;
    token_t name_token;
    ast_statement_node* block;
} class_node;

typedef struct ast_param_node {
    local_id_node* id;
    struct ast_param_node* next;
} ast_param_node;

typedef struct function_node {
    ast_statement_node base;
    token_t name_token;
    ast_param_node* params;
    ast_statement_node* block;
} function_node;

typedef struct getter_node {
    ast_statement_node base;
    token_t name_token;
    ast_statement_node* block;
} getter_node;

typedef struct setter_node {
    ast_statement_node base;
    token_t name_token;
    local_id_node* param;
    ast_statement_node* block;
} setter_node;

typedef struct expression_statement_node {
    ast_statement_node base;
    ast_node* exp;
}expression_statement_node;


typedef struct ast_argument_node {
    ast_node* exp;
    struct ast_argument_node* next;
} ast_argument_node;

typedef struct function_call_node {
    ast_node base;
    local_id_node* id_node;
    ast_argument_node* args_head;
} function_call_node;

typedef struct ifj_call_node {
    ast_node base;
    token_t func_name_token;
    ast_argument_node* args_head;
} ifj_call_node;

typedef struct block_node {
    ast_statement_node base;
    ast_statement_node* statement_list;
} block_node;




// Node creation functions
ast_node* create_number_node(token_t token);
ast_node* create_unary_op_node(token_t token, ast_node* exp);
ast_node* create_binary_op_node(token_t token, ast_node* left, ast_node* right);
ast_node* create_local_id_node(token_t token);
ast_node* create_global_id_node(token_t token);
ast_node* create_bool_node(token_t token);
ast_node* create_null_node(token_t token);
ast_node* create_type_node(token_t token);
ast_node* create_function_call_node(local_id_node* id, ast_argument_node* args);
ast_argument_node* create_argument_node(ast_node* exp);
ast_node* create_string_node(token_t token);
ast_node* create_ifj_call_node(token_t func_token, ast_argument_node* args);

// Statement functions
ast_statement_node* create_program_node();
ast_statement_node* create_if_node(ast_node* cond, ast_statement_node* true_b, ast_statement_node* false_b);
ast_statement_node* create_return_node(ast_node* exp);
ast_statement_node* create_while_node(ast_node* cond, ast_statement_node* block);
ast_statement_node* create_var_node(local_id_node* id);
ast_statement_node* create_class_node(token_t name_token, ast_statement_node* block);
ast_statement_node* create_function_node(token_t name, ast_param_node* params, ast_statement_node* block);
ast_statement_node* create_getter_node(token_t name, ast_statement_node* block);
ast_statement_node* create_setter_node(token_t name, local_id_node* param, ast_statement_node* block);
ast_statement_node* create_expression_statement_node(ast_node* exp);
ast_statement_node* create_block_node(ast_statement_node* list);

// other functions
ast_param_node* create_param_node(local_id_node* id);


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
void free_param_list(ast_param_node* param);
void free_argument_list(ast_argument_node* args);

void print_ast_statement(ast_statement_node* sta, int level);
void print_ast_expression(ast_node* exp, int level);
void print_param_list(ast_param_node* param, int level);
void print_argument_list(ast_argument_node* args, int level);

#endif // AST_H
