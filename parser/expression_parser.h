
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
    PR_ASSIGN,
    PR_OR,
    PR_AND,
    PR_EQ,
    PR_COMPARE,
    PR_ADD,
    PR_MUL,
    PR_UNARY
} precedence;

typedef enum {
    LOC_GENERAL,
    LOC_CONDITION,
    LOC_ARGUMENT
} expression_location;

ast_node* parse_expression(parser* p, expression_location loc);

#endif // EXPRESSION_PARSER_H


