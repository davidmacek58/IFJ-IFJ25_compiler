
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: ast-ext.h
*Autori: xkolaca00 (Adam Koláček),
*/


#ifndef AST_EXT_H
#define AST_EXT_H

// Includes
#include "token.h"
#include "symtable.h"
#include "scanner.h"
#include <stdbool.h>

// Enum for all the expression nodes
typedef enum {
    EXP_NUMBER_EXT,
    EXP_UNARY_OP_EXT,               // for example '!'
    EXP_BINARY_OP_EXT,
    EXP_LOCAL_ID_EXT,
    EXP_GLOBAL_ID_EXT,
    EXP_BOOL_EXT,                   // true / false
    EXP_NULL_EXT,
    EXP_TYPE_EXT,
    EXP_FUNC_CALL_EXT,
    EXP_STRING_EXT,
    EXP_IFJ_CALL_EXT,
    EXP_PAREN_EXT                   // parentheses
} exp_node_type_ext;


// Enum for all the statement nodes
typedef enum {
    STA_PROGRAM_EXT,
    STA_IF_EXT,
    STA_RETURN_EXT,
    STA_WHILE_EXT,
    STA_VAR_EXT,
    STA_CLASS_EXT,
    STA_FUNC_EXT,
    STA_GETTER_EXT,
    STA_SETTER_EXT,
    STA_EXPRESSION_STATEMENT_EXT,
    STA_BLOCK_EXT,
    STA_BLOCK_ONELINE_EXT,           // oneline block
    STA_ASSIGNMENT_EXT
} sta_node_type_ext;


// General node for extended AST expressions
typedef struct ast_node_ext {
    exp_node_type_ext type;
} ast_node_ext;


// General node for extended AST statements
typedef struct ast_statement_node_ext {
    sta_node_type_ext type;                     // extended type
    struct ast_statement_node_ext* next;        // pointer to next statement
} ast_statement_node_ext;


// --- Extended expression nodes ---

// Constant number node
typedef struct number_node_ext {
    ast_node_ext base;      
    token_t token;
    double value;
} number_node_ext;

// Unary operation node
typedef struct unary_op_node_ext {
    ast_node_ext base;
    token_t token;                              // for example '!'
    ast_node_ext* operand;                      // operand
} unary_op_node_ext;

// Binary operation node
typedef struct binary_op_node_ext {
    ast_node_ext base;      
    token_t token;                              // list of operands (+, -, *, /, &&, ||, ==, !=)
    ast_node_ext* left;                         // left operand
    ast_node_ext* right;                        // right operand
} binary_op_node_ext;

// Local id node
typedef struct local_id_node_ext {
    ast_node_ext base;
    token_t token;
    ST_data* sym_entry;                         // sym_entry = symtable_search(...)
} local_id_node_ext;

// Global id node
typedef struct global_id_node_ext {
    ast_node_ext base;
    token_t token;
    ST_data* sym_entry;
} global_id_node_ext;

// Bool node
typedef struct bool_node_ext {
    ast_node_ext base;
    bool value;                                 // true or false
    token_t token;
} bool_node_ext;

// Null node
typedef struct null_node_ext {
    ast_node_ext base;
    token_t token;
} null_node_ext;

// Type node
typedef struct type_node_ext {
    ast_node_ext base;
    token_t token;
    ST_data* sym_entry;
} type_node_ext;

// String node
typedef struct string_node_ext {
    ast_node_ext base;
    token_t token;
    char* str;
} string_node_ext;

// Parenthesses node
typedef struct paren_node_ext {
    ast_node_ext base;
    ast_node_ext* inner;                        // node inside the parentheses
} paren_node_ext;


// --- Extended Statement nodes ---

// Main extended (program) node
typedef struct program_node_ext {
    ast_statement_node_ext base;
    ast_statement_node_ext* start;
    symtable_t symtab;                          // global variables
} program_node_ext;

// If node
typedef struct if_node_ext {
    ast_statement_node_ext base;
    ast_node_ext* cond;                         // condition
    ast_statement_node_ext* true_b;             // true branch
    ast_statement_node_ext* false_b;            // false branch
    symtable_t symtab;
} if_node_ext;

// Return node
typedef struct return_node_ext {
    ast_statement_node_ext base;
    ast_node_ext* exp;                          // return value
} return_node_ext;

// While node
typedef struct while_node_ext {
    ast_statement_node_ext base;
    ast_node_ext* cond;
    ast_statement_node_ext* block;
    symtable_t symtab;
} while_node_ext;

// Var node
typedef struct var_decl_node_ext {
    ast_statement_node_ext base;
    local_id_node_ext* id_node;
    type_node_ext* type;
} var_decl_node_ext;

// Class node
typedef struct class_node_ext {
    ast_statement_node_ext base;
    token_t name_token;
    ast_statement_node_ext* block;
    symtable_t symtab;
} class_node_ext;

// Parameter node
typedef struct ast_param_node_ext {
    local_id_node_ext* id;
    struct ast_param_node_ext* next;
} ast_param_node_ext;

// Function node
typedef struct function_node_ext {
    ast_statement_node_ext base;
    token_t name_token;
    ast_param_node_ext* params;
    ast_statement_node_ext* block;
    symtable_t symtab; 
    ST_data* sym_entry;
} function_node_ext;

// Getter node
typedef struct getter_node_ext {
    ast_statement_node_ext base;
    token_t name_token;
    ast_statement_node_ext* block;
    symtable_t symtab;
    ST_data* sym_entry;
} getter_node_ext;

// Setter node
typedef struct setter_node_ext {
    ast_statement_node_ext base;
    token_t name_token;
    ast_param_node_ext* param;
    ast_statement_node_ext* block;
    symtable_t symtab;
    ST_data* sym_entry;
} setter_node_ext;

// Expression statement node
typedef struct expression_statement_node_ext {
    ast_statement_node_ext base;
    ast_node_ext* exp;
} expression_statement_node_ext;

// Argument node
typedef struct ast_argument_node_ext {
    ast_node_ext* exp;
    struct ast_argument_node_ext* next;
} ast_argument_node_ext;

// Function call node
typedef struct function_call_node_ext {
    ast_node_ext base;
    local_id_node_ext* id_node;
    ast_argument_node_ext* args_head;
    ST_data* sym_entry;
} function_call_node_ext;

// IFJ call node
typedef struct ifj_call_node_ext {
    ast_node_ext base;
    token_t func_name_token;
    ast_argument_node_ext* args_head;
    ST_data* builtin_info;
} ifj_call_node_ext;

// Block node
typedef struct block_node_ext {
    ast_statement_node_ext base;
    ast_statement_node_ext* statement_list;
    symtable_t symtab;
} block_node_ext;

// Block one-line node
typedef struct block_oneline_node_ext {
    ast_statement_node_ext base;
    ast_node_ext* expr;
    symtable_t symtab;
} block_oneline_node_ext;

// Assignment node
typedef struct assignment_node_ext {
    ast_statement_node_ext base;
    local_id_node_ext* id_node;
    ast_node_ext* expr;
} assignment_node_ext;


// --- Expression node creation functions ---
ast_node_ext* create_number_node_ext(token_t token);
ast_node_ext* create_unary_op_node_ext(token_t token, ast_node_ext* operand);
ast_node_ext* create_binary_op_node_ext(token_t token, ast_node_ext* left, ast_node_ext* right);
ast_node_ext* create_local_id_node_ext(token_t token, ST_data* sym_entry);
ast_node_ext* create_global_id_node_ext(token_t token, ST_data* sym_entry);
ast_node_ext* create_bool_node_ext(token_t token, bool value);
ast_node_ext* create_null_node_ext(token_t token);
ast_node_ext* create_type_node_ext(token_t token, ST_data* sym_entry);
ast_node_ext* create_function_call_node_ext(local_id_node_ext* id, ast_argument_node_ext* args);
ast_argument_node_ext* create_argument_node_ext(ast_node_ext* exp);
ast_node_ext* create_string_node_ext(token_t token);
ast_node_ext* create_ifj_call_node_ext(token_t func_token, ast_argument_node_ext* args);
ast_node_ext* create_paren_node_ext(ast_node_ext* inner);

// --- Statement node creation functions ---
ast_statement_node_ext* create_program_node_ext();
ast_statement_node_ext* create_if_node_ext(ast_node_ext* cond, ast_statement_node_ext* true_b, ast_statement_node_ext* false_b);
ast_statement_node_ext* create_return_node_ext(ast_node_ext* exp);
ast_statement_node_ext* create_while_node_ext(ast_node_ext* cond, ast_statement_node_ext* block);
ast_statement_node_ext* create_var_node_ext(local_id_node_ext* id_node, type_node_ext* type);
ast_statement_node_ext* create_class_node_ext(token_t name_token, ast_statement_node_ext* block);
ast_statement_node_ext* create_function_node_ext(token_t name_token, ast_param_node_ext* params, ast_statement_node_ext* block);
ast_statement_node_ext* create_getter_node_ext(token_t name_token, ast_statement_node_ext* block);
ast_statement_node_ext* create_setter_node_ext(token_t name_token, ast_param_node_ext* param, ast_statement_node_ext* block);
ast_statement_node_ext* create_expression_statement_node_ext(ast_node_ext* exp);
ast_statement_node_ext* create_block_node_ext(ast_statement_node_ext* list);
ast_statement_node_ext* create_block_oneline_node_ext(ast_node_ext* expr);
ast_statement_node_ext* create_assignment_node_ext(local_id_node_ext* id_node, ast_node_ext* expr);

// --- Other node creation functions ---
ast_param_node_ext* create_param_node_ext(local_id_node_ext* id);


// --- AST free functions ---
void free_ast_expression_ext(ast_node_ext* exp);
void free_ast_statement_ext(ast_statement_node_ext* sta);

// --- AST print functions ---
void print_ast_expression_ext(ast_node_ext* exp, int level);
void print_ast_statement_ext(ast_statement_node_ext* sta, int level);


#endif // AST_EXT_H