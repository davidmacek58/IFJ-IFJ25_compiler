
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: parser.h
*Autori: xschorj00 (Jan Schoř),
*/

#ifndef PARSER_H
#define PARSER_H

#include "scanner.h"
#include "ast.h"

#include <stdbool.h>

#define SYNTAX_ERROR_CODE 2
#define MALLOC_ERROR_CODE 99

typedef struct parser {
    token_t prev_token;
    token_t curr_token;
    reader* reader;
    int parser_err_code;
    bool in_func;
} parser;

/**
 * @brief Initializes new parser.
 * 
 * Allocates memory for the struct and sets general values.
 * 
 * @param r Pointer to the initialized reader.
 * @return Pointer to the initialized parser.
 */
parser* parser_init(reader* r);


/**
 * @brief Disposes lastly stored tokens
 * 
 * @param p Pointer to the parser.
 */
void parser_dispose(parser* p);


/**
 * @brief Creates the AST structure.
 * 
 * Reads all the tokens from scanner until EOF.
 * Parses them and creates nodes for the tree.
 * 
 * @param p Pointer to the initialized parser.
 * @return Pointer to the root of AST.
 */
ast_statement_node* parse(parser* p);

void next_token(parser* p);
void process_token(parser* p, token_type expected_type);

void syntax_error(parser* p, const char* err_msg);
void* malloc_error(parser* p);

#endif // PARSER_H
