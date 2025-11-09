
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: expression_parser.h
*Autori: xschorj00 (Jan Schoř),
*/


#ifndef EXPRESSION_PARSER_H
#define EXPRESSION_PARSER_H

#include <stdbool.h>

#include "parser.h"
#include "ast.h"

typedef enum {
    PR_NONE,
    PR_PAR,
    PR_OR,
    PR_AND,
    PR_EQ,
    PR_COMPARE,
    PR_ADD,
    PR_MUL,
    PR_UNARY
} precedence;

ast_node* parse_expression(parser* p, bool is_terminating_paren);

#endif // EXPRESSION_PARSER_H


