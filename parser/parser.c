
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
static ast_statement_node* parse_return_statement(parser* p);
static ast_statement_node* parse_while_statement(parser* p);
static ast_statement_node* parse_var_statement(parser* p);
static ast_statement_node* parse_class_statement(parser* p);
static ast_statement_node* parse_static(parser* p);
static ast_statement_node* parse_expression_statement(parser* p);
static ast_statement_node* parse_block_statement(parser* p);

static ast_param_node* parse_parameter_list(parser* p);

// Helpful functions
void syntax_error(parser* p, const char* err_msg) {
    // Calling only first szntax error
    if (p->parser_err_code) return;
    p->parser_err_code = SYNTAX_ERROR_CODE;

    fprintf(stderr, "Syntax error: %s, got token: %d\n", err_msg, p->curr_token.type); // !ERR
}

void* malloc_error(parser* p) {
    if (p->parser_err_code) return NULL;
    p->parser_err_code = MALLOC_ERROR_CODE;

    fprintf(stderr, "Internal error with malloc.\n");
    return NULL;
}

void next_token(parser* p) {
    if (p->parser_err_code) return;

    if (p->prev_token.rt != NULL) {
        raw_token_dispose(p->prev_token.rt);
    }

    p->prev_token = p->curr_token;

    int err_code = get_token(&(p->curr_token), p->reader);
    if (err_code != 0) {
        p->parser_err_code = err_code;
        p->curr_token.type = TT_END_OF_FILE;
    }
}

void process_token(parser* p, token_type expected_type) {
    if (p->parser_err_code) return;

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

    while (p->curr_token.type != end_token && !p->parser_err_code) {
        ast_statement_node* new_statement = parse_statement(p);
        if (p->parser_err_code) {
            free_ast_statement(head);
            return NULL;
        }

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
    if (p->parser_err_code) return NULL;

    switch (p->curr_token.type) {
        case TT_KW_if:
            return parse_if_statement(p);

        case TT_KW_return:
            return parse_return_statement(p);

        case TT_KW_while:
            return parse_while_statement(p);

        case TT_KW_var:
            return parse_var_statement(p);
        
        case TT_KW_class:
            return parse_class_statement(p);

        case TT_KW_static:
            if (p->in_func) {
                syntax_error(p, "Nested functions (static) are not allowed");
                return NULL;
            }
            return  parse_static(p);

        case TT_L_CURLY_BR:
            return parse_block_statement(p);

        case TT_EOL:
            // ! maybe not needed, test
            process_token(p, TT_EOL);
            return NULL;

        default:
            return parse_expression_statement(p);
    }
}

static ast_statement_node* parse_if_statement(parser* p) {
    process_token(p, TT_KW_if);
    if (p->curr_token.type != TT_LPAR) {
        syntax_error(p, "Expected expression in () after if kewword");
        return NULL;  
    }
    process_token(p, TT_LPAR);
    ast_node* condition = parse_expression(p, LOC_CONDITION);
    if (!condition) return malloc_error(p);
    process_token(p, TT_RPAR); // TODO: EOL between ) and { ???
    process_token(p, TT_L_CURLY_BR);

    ast_statement_node* true_branch = parse_statement_list(p, TT_R_CURLY_BR);
    if (p->parser_err_code) return NULL;
    process_token(p, TT_R_CURLY_BR);

    ast_statement_node* false_branch = NULL;

    if (!p->parser_err_code && p->curr_token.type == TT_KW_else) {
        next_token(p);
        process_token(p, TT_L_CURLY_BR);
        false_branch = parse_statement_list(p, TT_R_CURLY_BR);
        if (p->parser_err_code) return NULL;
        process_token(p, TT_R_CURLY_BR);
    }

    ast_statement_node* if_node = create_if_node(condition, true_branch, false_branch);
    if (!if_node) {
        free_ast_expression(condition);
        free_ast_statement(true_branch);
        free_ast_statement(false_branch);
        return malloc_error(p);
    } 
    return if_node;
}

static ast_statement_node* parse_return_statement(parser* p) {
    process_token(p, TT_KW_return);
    ast_node* expr = NULL;

    if (p->curr_token.type != TT_EOL && p->curr_token.type != TT_END_OF_FILE) {
        expr = parse_expression(p, LOC_GENERAL);
        if (!expr) return malloc_error(p);
    }
    
    if (p->curr_token.type == TT_EOL) {
        process_token(p, TT_EOL);
    } else if (p->curr_token.type != TT_END_OF_FILE) {
        syntax_error(p, "Expected EOL or EOF after return statement");
        return NULL;
    }

    ast_statement_node* return_node = create_return_node(expr);
    if (!return_node) {
        free_ast_expression(expr);
        return malloc_error(p);
    }

    return return_node;
}

static ast_statement_node* parse_while_statement(parser* p) {
    process_token(p, TT_KW_while);
    if (p->curr_token.type != TT_LPAR) {
        syntax_error(p, "Expected expression in () after while kewword");
        return NULL;  
    }
    process_token(p, TT_LPAR);
    ast_node* condition = parse_expression(p, LOC_CONDITION);
    if (!condition) return malloc_error(p);

    process_token(p, TT_RPAR); // TODO: EOL between ) and { ???
    process_token(p, TT_L_CURLY_BR);

    ast_statement_node* block = parse_statement_list(p, TT_R_CURLY_BR);
    if (p->parser_err_code) return NULL;

    process_token(p, TT_R_CURLY_BR);

    ast_statement_node* node = create_while_node(condition, block);
    if (!node) {
        free_ast_expression(condition);
        free_ast_statement(block);
        return malloc_error(p);
    }
    return node;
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
    if (!id_node) {
        raw_token_dispose(id_token.rt);
        return malloc_error(p);
    }

    if (p->curr_token.type == TT_EOL) {
        process_token(p, TT_EOL);
    } else if (p->curr_token.type != TT_END_OF_FILE) {
        syntax_error(p, "Expected EOL or EOF after variable declaration");
        free_ast_expression((ast_node*)id_node);
        return NULL;
    }

    ast_statement_node* node = create_var_node(id_node);
    if (!node) {
        free_ast_expression((ast_node*)id_node);
        return malloc_error(p);
    }
    return node;
}

static ast_statement_node* parse_class_statement(parser* p) {
    process_token(p, TT_KW_class);
    token_t name_token = p->curr_token;

    if (p->curr_token.type == TT_LOCAL_ID) {
        p->curr_token.rt = NULL;
        next_token(p);
    } else {
        syntax_error(p, "Expected class name after 'class'"); //! ERR
        return NULL;
    }

    process_token(p, TT_L_CURLY_BR);
    ast_statement_node* block = parse_statement_list(p, TT_R_CURLY_BR);
    if (p->parser_err_code) {
        raw_token_dispose(name_token.rt);
        return NULL;
    }
    process_token(p, TT_R_CURLY_BR);

    ast_statement_node* node = create_class_node(name_token, block);
    if (!node) {
        raw_token_dispose(name_token.rt);
        free_ast_statement(block);
        return malloc_error(p);
    }
    return node;
}

static ast_statement_node* parse_static(parser* p) {
    process_token(p, TT_KW_static);

    if (p->curr_token.type != TT_LOCAL_ID) {
        syntax_error(p, "Expected identifier after 'static'");
        return NULL;
    }

    token_t name_token = p->curr_token;
    p->curr_token.rt = NULL;
    next_token(p);

    bool previous_state = p->in_func;
    p->in_func = true;
    ast_statement_node* created_node = NULL;

    switch (p->curr_token.type) {
        case TT_LPAR: {
            ast_param_node* params = parse_parameter_list(p);
            if (!params && p->parser_err_code) {
                raw_token_dispose(name_token.rt);
                return malloc_error(p);
            }

            if (p->parser_err_code) {
                raw_token_dispose(name_token.rt);
                return NULL; // ?
            } else {
                process_token(p, TT_L_CURLY_BR);
                ast_statement_node* block = parse_statement_list(p, TT_R_CURLY_BR);
                if (p->parser_err_code) return NULL;
                process_token(p, TT_R_CURLY_BR);
                created_node = create_function_node(name_token, params, block);
            }
            break;
        }

        case TT_L_CURLY_BR: {
            process_token(p, TT_L_CURLY_BR);
            ast_statement_node* block = parse_statement_list(p, TT_R_CURLY_BR);
            if (p->parser_err_code) return NULL;
            process_token(p, TT_R_CURLY_BR);

            created_node = create_getter_node(name_token, block);
            break;
        }

        case TT_ASSIGN: {
            next_token(p);
            process_token(p, TT_LPAR);

            if (p->curr_token.type != TT_LOCAL_ID) {
                syntax_error(p, "Expected single parameter name for setter"); //! ERR
                raw_token_dispose(name_token.rt);
            } else {
                token_t param_token = p->curr_token;
                p->curr_token.rt = NULL;
                next_token(p);
                local_id_node* param_node = (local_id_node*)create_local_id_node(param_token);
                if (!param_node) {
                    raw_token_dispose(name_token.rt);
                    return malloc_error(p);
                }

                process_token(p, TT_RPAR);
                process_token(p, TT_L_CURLY_BR);
                ast_statement_node* block = parse_statement_list(p, TT_R_CURLY_BR);
                if (p->parser_err_code) return NULL;
                process_token(p, TT_R_CURLY_BR);

                created_node = create_setter_node(name_token, param_node, block);
            }
            break;
        }

        default: {
            syntax_error(p, "Invalid syntax after static KW (expected '(', '{', or '=')"); //! ERR
            raw_token_dispose(name_token.rt);
        }
    }

    p->in_func = previous_state;    
    if (!created_node) return malloc_error(p);
    return created_node;
}

static ast_statement_node* parse_expression_statement(parser* p) {
    ast_node* exp = parse_expression(p, LOC_GENERAL);
    if (!exp) return NULL;

    if (p->curr_token.type == TT_EOL) {
        process_token(p, TT_EOL);
    } else if (p->curr_token.type != TT_END_OF_FILE) {
        syntax_error(p, "Expected EOL or EOF after expression statement"); //! ERR
        free_ast_expression(exp);
        return NULL;
    }

    ast_statement_node* node = create_expression_statement_node(exp);
    if (!node) {
        free_ast_expression(exp);
        return malloc_error(p);
    }
    return node;

}

static ast_statement_node* parse_block_statement(parser* p) {
    process_token(p, TT_L_CURLY_BR);
    ast_statement_node* list = parse_statement_list(p, TT_R_CURLY_BR);
    if (p->parser_err_code) return NULL;
    process_token(p, TT_R_CURLY_BR);

    ast_statement_node* node = create_block_node(list);
    if (!node) return malloc_error(p);
    return node;
}





// --- Other functions ---

static ast_param_node* parse_parameter_list(parser* p) {
    process_token(p, TT_LPAR);
    ast_param_node* head = NULL;
    ast_param_node* current = NULL;

    if (p->curr_token.type == TT_RPAR) {
        next_token(p);
        return NULL;
    }

    if (p->curr_token.type != TT_LOCAL_ID) {
        syntax_error(p, "Expected parameter name"); //! ERR
        return NULL;
    }

    token_t param_token = p->curr_token;
    p->curr_token.rt = NULL;
    next_token(p);

    local_id_node* param_id = (local_id_node*)create_local_id_node(param_token);
    if (!param_id) {
        free_param_list(head);
        return malloc_error(p);
    }
    ast_param_node* new_param = create_param_node(param_id);
    if (!new_param) {
        free_param_list(head);
        return malloc_error(p);
    }
    head = current = new_param;

    while (p->curr_token.type == TT_COMMA) {
        next_token(p);

        if (p->curr_token.type != TT_LOCAL_ID) {
            syntax_error(p, "Expected parameter name after comma"); //! ERR
            free_param_list(head);
            return NULL;
        }

        param_token = p->curr_token;
        p->curr_token.rt = NULL;
        next_token(p);

        param_id = (local_id_node*)create_local_id_node(param_token);
        if (!param_id) {
            free_param_list(head);
            return malloc_error(p);
        }

        new_param = create_param_node(param_id);
        if (!new_param) {
            free_param_list(head);
            return malloc_error(p);
        }

        current->next = new_param;
        current = new_param;
    }

    process_token(p, TT_RPAR);
    return head;
}


// --- General functios ---

parser* parser_init(reader* r) {
    parser* p = malloc(sizeof(parser));
    if (!p) return NULL;

    p->reader = r;
    p->parser_err_code = 0;
    p->in_func = false;
    p->curr_token.rt = NULL;
    p->prev_token.rt = NULL;

    int err_code = get_token(&(p->curr_token), p->reader);
    if (err_code != 0) {
        p->parser_err_code = err_code;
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
    if (p->parser_err_code) return NULL;

    // can start with EOL
    while (p->curr_token.type == TT_EOL) {
        next_token(p);
    }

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
    

    ast_statement_node* root = create_program_node();
    if (!root) return malloc_error(p);


    ast_statement_node* main_statement = parse_statement(p);
    if (!main_statement) {
        free_ast_statement(root);
        return NULL;
    }

    if (p->parser_err_code) {
        free_ast_statement(main_statement);
        free_ast_statement(root);
        return NULL;
    }

    if (main_statement == NULL) {
        syntax_error(p, "Expected 'class Program' after import header, found empty file.");
        free_ast_statement(root);
        return NULL;
    }

    if (main_statement->type != STA_CLASS) {
        syntax_error(p, "Expected 'class Program' after import header");
        free_ast_statement(main_statement);
        free_ast_statement(root);
        return NULL;
    }

    class_node* main_class = (class_node*)main_statement;
    if (strcmp(main_class->name_token.rt->str, "Program") != 0) {
        syntax_error(p, "The main class must be named 'Program'");
        free_ast_statement(main_statement);
        free_ast_statement(root);
        return NULL;
    }

    ((program_node*)root)->start = main_statement;


    if (p->parser_err_code) {
        free_ast_statement(root);
        return NULL;
    }

    while (p->curr_token.type == TT_EOL) {
        next_token(p);
    }

    if (p->curr_token.type != TT_END_OF_FILE) {
        syntax_error(p, "EOF expected");
        free_ast_statement(root);
        return NULL;
    }

    return root;
}
