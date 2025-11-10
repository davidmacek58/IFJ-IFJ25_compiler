
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: parser.c
*Autori: xschorj00 (Jan Schoř),
*/

#include "parser.h"
#include "ast.h"
#include "expression_parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Private declarations ---

// Statement functions
static ast_statement_node* parse_statement_list(parser* p, token_type end_token);
static ast_statement_node* parse_statement(parser* p);
static ast_statement_node* parse_if_statement(parser* p);
static ast_statement_node* parse_assignment_statement(parser* p);
static ast_statement_node* parse_return_statement(parser* p);
static ast_statement_node* parse_while_statement(parser* p);
static ast_statement_node* parse_var_statement(parser* p);

// Helpful functions
void syntax_error(parser* p, const char* err_msg) {
    // Calling only first szntax error
    if (p->error_flag) return;
    p->error_flag = 1;

    fprintf(stderr, "Syntax error: %s, got token: %d", err_msg, p->curr_token.type); // !ERR
}

void next_token(parser* p) {
    if (p->error_flag) return;

    if (p->prev_token.rt != NULL) {
        raw_token_dispose(p->prev_token.rt);
    }

    p->prev_token = p->curr_token;

    int err_code = get_token(&(p->curr_token), p->reader);
    if (err_code != 0) {
        fprintf(stderr, "Lexical error: %d\n", err_code); // !ERR

        p->error_flag = 1;
        p->curr_token.type = TT_END_OF_FILE;
    }
}

void process_token(parser* p, token_type expected_type) {
    if (p->error_flag) return;

    if (p->curr_token.type == expected_type) {
        next_token(p);
    } else {
        char err_msg[100];
        sprintf(err_msg, "Expected token %d", expected_type);
        syntax_error(p, err_msg);
    }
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

        case TT_KW_while:
            return parse_while_statement(p);

        case TT_KW_var:
            return parse_var_statement(p);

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
    ast_node* condition = parse_expression(p, true);
    process_token(p, TT_RPAR); // TODO: EOL between ) and { ???
    process_token(p, TT_L_CURLY_BR);

    ast_statement_node* true_branch = parse_statement_list(p, TT_R_CURLY_BR);
    process_token(p, TT_R_CURLY_BR);

    ast_statement_node* false_branch = NULL;

    if (!p->error_flag && p->curr_token.type == TT_KW_else) {
        next_token(p);
        process_token(p, TT_L_CURLY_BR);
        false_branch = parse_statement_list(p, TT_R_CURLY_BR);
        process_token(p, TT_R_CURLY_BR);
    }

    return create_if_node(condition, true_branch, false_branch);
}

static ast_statement_node* parse_assignment_statement(parser* p) {
    token_t id_token = p->curr_token;
    p->curr_token.rt = NULL;
    process_token(p, TT_LOCAL_ID);
    local_id_node* id_node = (local_id_node*)create_local_id_node(id_token);
    process_token(p, TT_ASSIGN);
    ast_node* exp = parse_expression(p, false);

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
        expr = parse_expression(p, false);
    }
    
    if (p->curr_token.type == TT_EOL) { // TODO: merge into function
        process_token(p, TT_EOL);
    } else if (p->curr_token.type != TT_END_OF_FILE) {
        syntax_error(p, "Expected EOL or EOF after return statement");
    }

    return create_return_node(expr);
}

static ast_statement_node* parse_while_statement(parser* p) {
    process_token(p, TT_KW_while);
    process_token(p, TT_LPAR);
    ast_node* condition = parse_expression(p, true);

    if (p->error_flag) {
        free_ast_expression(condition);
        return NULL;
    }

    process_token(p, TT_RPAR); // TODO: EOL between ) and { ???
    process_token(p, TT_L_CURLY_BR);

    ast_statement_node* block = parse_statement_list(p, TT_R_CURLY_BR);

    process_token(p, TT_R_CURLY_BR);

    return create_while_node(condition, block);
}

static ast_statement_node* parse_var_statement(parser* p) {
    process_token(p, TT_KW_var);

    if (p->curr_token.type != TT_LOCAL_ID) {
        syntax_error(p, "Expected variable name after 'var'");
        return NULL;
    }

    token_t id_token = p->curr_token;
    p->curr_token.rt = NULL;
    next_token(p);

    local_id_node* id_node = (local_id_node*)create_local_id_node(id_token);

    if (p->curr_token.type == TT_EOL) {
        process_token(p, TT_EOL);
    } else if (p->curr_token.type != TT_END_OF_FILE) {
        syntax_error(p, "Expected EOL or EOF after variable declaration");
        free_ast_expression((ast_node*)id_node);
        return NULL;
    }

    return create_var_node(id_node);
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
        fprintf(stderr, "Lexical error: %d\n", err_code); // !ERR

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

    /* // Lexical error 1 rn
    // Check for important first line
    if (p->curr_token.type == TT_KW_import) {
        next_token(p);
    } else {
        syntax_error(p, "Program must start with line 'import \"ifj25\" for Ifj'"); //! ERR
        return NULL;
    }

    if (p->curr_token.type == TT_STRING) {
        if (strcmp(p->curr_token.rt->str, "ifj25") != 0) {
            syntax_error(p, "Expected string \"ifj25\" after 'import'");
            return NULL;
        }
        next_token(p);
    } else {
        syntax_error(p, "Expected string \"ifj25\" after 'import'"); //! ERR
        return NULL;
    }

    if (p->curr_token.type == TT_KW_for) {
        next_token(p);
    } else {
        syntax_error(p, "Expected 'for' after import string"); //! ERR
        return NULL;
    }

    if (p->curr_token.type == TT_KW_Ifj) {
        next_token(p);
    } else {
        syntax_error(p, "Expected 'Ifj' after 'for'"); //! ERR
        return NULL;
    }

    if (p->curr_token.type == TT_EOL) {
        next_token(p);
    } else {
        syntax_error(p, "Expected End of Line after import header"); //! ERR
        return NULL;
    }
    */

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
