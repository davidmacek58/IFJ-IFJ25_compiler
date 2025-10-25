
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: parser.c
*Autori: xschorj00 (Jan Schoř),
*/

#include "parser.h"
#include "ast.h"

#include <stdio.h>
#include <stdlib.h>

// private declarations
static ast_node* parse_expression(parser* p);
static ast_node* parse_term(parser* p);
static ast_node* parse_factor(parser* p);

// helpful functions
static void syntax_error(parser* p, const char* err_msg) {
    // Calling only first szntax error
    if (p->error_flag) return;
    p->error_flag = 1;

    fprintf(stderr, "Syntax error: %s, got token: %d", err_msg, p->curr_token.type);
}

static void next_token(parser* p) {
    if (p->error_flag) return;

    if (p->prev_token.rt != NULL) {
        raw_token_dispose(p->prev_token.rt);
    }

    p->prev_token = p->curr_token;

    int err_code = get_token(&(p->curr_token), p->reader);
    if (err_code != 0) {
        fprintf(stderr, "Lexical error: %d\n", err_code);

        p->error_flag = 1;
        p->curr_token.type = TT_END_OF_FILE;
    }
}

static void process_token(parser* p, token_type expected_type) {
    if (p->error_flag) return;

    if (p->curr_token.type == expected_type) {
        next_token(p);
    } else {
        char err_msg[100];
        sprintf(err_msg, "Expected token %d", expected_type);
        syntax_error(p, err_msg);
    }
}


// specific process functions
static ast_node* parse_factor(parser* p) { // number or brackets
    if (p->error_flag) return NULL;
    token_t token = p->curr_token;

    if (token.type == TT_UINT) {
        p->curr_token.rt = NULL;
        process_token(p, TT_UINT);
        return create_number_node(token); 
        
    } else if (token.type == TT_LPAR) {
        process_token(p, TT_LPAR);
        ast_node* node = parse_expression(p);
        process_token(p, TT_RPAR);
        return node;
    }

    syntax_error(p, "Expected number or '('");
    return NULL;
}


static ast_node* parse_term(parser* p) { // / or *
    if (p->error_flag) return NULL;

    ast_node* node = parse_factor(p);

    while ( !p->error_flag && (p->curr_token.type == TT_MUL || p->curr_token.type == TT_DIV) ) {
        token_t op_token = p->curr_token;

        p->curr_token.rt = NULL;

        // process_token(p, op_token.type);
        if (op_token.type == TT_MUL) {
            process_token(p, TT_MUL);
        } else {
            process_token(p, TT_DIV);
        }

        ast_node* right = parse_factor(p);
        node = create_binary_op_node(op_token, node, right);
    }

    return node;
}


static ast_node* parse_expression(parser* p) { // + or -
    if (p->error_flag) return NULL;

    ast_node* node = parse_term(p);

    while ( !p->error_flag && (p->curr_token.type == TT_PLUS || p->curr_token.type == TT_MINUS) ) {
        token_t op_token = p->curr_token;

        p->curr_token.rt = NULL;

        // process_token(p, op_token.type);
        if (op_token.type == TT_PLUS) {
            process_token(p, TT_PLUS);
        } else {
            process_token(p, TT_MINUS);
        }

        ast_node* right = parse_term(p);

        node = create_binary_op_node(op_token, node, right);
    }

    return node;
}

parser* parser_init(reader* r) {
    parser* p = malloc(sizeof(parser));
    if (!p) return NULL;

    p->reader = r;
    p->error_flag = 0;
    p->curr_token.rt = NULL;
    p->prev_token.rt = NULL;

    int err_code = get_token(&(p->curr_token), p->reader);
    if (err_code != 0) {
        fprintf(stderr, "Lexical error: %d\n", err_code);

        p->error_flag = 1;
        p->curr_token.type = TT_END_OF_FILE;
    }

    return p;
}

void parser_dispose(parser* p) {
    if (!p) return;

    if (p->prev_token.rt != NULL) {
        raw_token_dispose(p->prev_token.rt);
    }

    if (p->curr_token.rt != NULL) {
        raw_token_dispose(p->curr_token.rt);
    }

    free(p);
}

ast_node* parse(parser* p) {
    if (p->error_flag) return NULL;

    ast_node* root = parse_expression(p);
    if (p->error_flag) {
        free_ast(root);
        return NULL;
    }

    if (p->curr_token.type != TT_END_OF_FILE) {
        syntax_error(p, "Expected EOF");
        return NULL;
    }

    return root;
}
