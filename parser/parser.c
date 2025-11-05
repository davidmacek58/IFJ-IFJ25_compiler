
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: parser.c
*Autori: xschorj00 (Jan Schoř),
*/

#include "parser.h"
#include "ast.h"

#include <stdio.h>
#include <stdlib.h>

// --- Private declarations ---

// Exp functions
static ast_node* parse_expression(parser* p);
static ast_node* parse_term(parser* p);
static ast_node* parse_factor(parser* p);

// Statement functions
static ast_statement_node* parse_statement_list(parser* p, token_type end_token);
static ast_statement_node* parse_statement(parser* p);
static ast_statement_node* parse_if_statement(parser* p);
static ast_statement_node* parse_assignment_statement(parser* p);
static ast_statement_node* parse_return_statement(parser* p);

// Helpful functions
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


// --- Expression functions ---

static ast_node* parse_factor(parser* p) { // number, id or brackets
    if (p->error_flag) return NULL;
    token_t token = p->curr_token;

    if (token.type == TT_UINT) {
        p->curr_token.rt = NULL;
        process_token(p, TT_UINT);
        return create_number_node(token); 
        
    } else if (token.type == TT_LOCAL_ID) {
        p->curr_token.rt = NULL;
        process_token(p, TT_LOCAL_ID);
        return create_local_id_node(token); 

    } else if (token.type == TT_LPAR) {
        process_token(p, TT_LPAR);
        ast_node* node = parse_expression(p);
        process_token(p, TT_RPAR);
        return node;
    }

    syntax_error(p, "Expected number, id or '('");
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


// --- Statement functions ---

static ast_statement_node* parse_statement_list(parser* p, token_type end_token) {
    ast_statement_node* head = NULL;
    ast_statement_node* current = NULL;

    while (p->curr_token.type != end_token && !p->error_flag) {
        ast_statement_node* new_statement = parse_statement(p);

        if (new_statement) {
            if (head == NULL) {
                head = new_statement;
            } else {
                current->next = new_statement;
            }

            current = new_statement;
        }
    }

    return head;
}

static ast_statement_node* parse_statement(parser* p) {
    if (p->error_flag) return NULL;

    switch (p->curr_token.type) {
        case TT_KW_if:
            return parse_if_statement(p);

        case TT_KW_return:
            return parse_return_statement(p);

        case TT_LOCAL_ID:
            // TODO: check for functions
            return parse_assignment_statement(p);

        case TT_EOL:
            // ! maybe not needed, test
            process_token(p, TT_EOL);
            return NULL;

        default:
            syntax_error(p, "Unknown token");
            return NULL;
    }
}

static ast_statement_node* parse_if_statement(parser* p) {
    process_token(p, TT_KW_if);
    process_token(p, TT_LPAR);
    ast_node* condition = parse_expression(p);
    process_token(p, TT_RPAR);
    process_token(p, TT_L_CURLY_BR);

    ast_statement_node* true_branch = parse_statement_list(p, TT_R_CURLY_BR);
    process_token(p, TT_R_CURLY_BR);

    ast_statement_node* false_branch = NULL; // TODO: else here

    return create_if_node(condition, true_branch, false_branch);
}

static ast_statement_node* parse_assignment_statement(parser* p) {
    token_t id_token = p->curr_token;
    p->curr_token.rt = NULL;
    process_token(p, TT_LOCAL_ID);
    local_id_node* id_node = (local_id_node*)create_local_id_node(id_token);
    process_token(p, TT_ASSIGN);
    ast_node* exp = parse_expression(p);

    if (p->curr_token.type == TT_EOL) { // TODO: merge into function
        process_token(p, TT_EOL);
    } else if (p->curr_token.type != TT_END_OF_FILE) {
        syntax_error(p, "Expected EOL or EOF after assignment statement");
    }

    return create_assignment_node(id_node, exp);
}

static ast_statement_node* parse_return_statement(parser* p) {
    process_token(p, TT_KW_return);
    ast_node* expr = NULL;

    if (p->curr_token.type != TT_EOL && p->curr_token.type != TT_END_OF_FILE) {
        expr = parse_expression(p);
    }
    
    if (p->curr_token.type == TT_EOL) { // TODO: merge into function
        process_token(p, TT_EOL);
    } else if (p->curr_token.type != TT_END_OF_FILE) {
        syntax_error(p, "Expected EOL or EOF after return statement");
    }

    return create_return_node(expr);
}


// --- General functios ---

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

ast_statement_node* parse(parser* p) {
    if (p->error_flag) return NULL;

    ast_statement_node* root = create_program_node();

    ((program_node*)root)->start = parse_statement_list(p, TT_END_OF_FILE);

    if (p->error_flag) {
        free_ast_statement(root);
        return NULL;
    }

    if (p->curr_token.type != TT_END_OF_FILE) {
        syntax_error(p, "EOF expected");
        free_ast_statement(root);
        return NULL;
    }

    return root;
}
