
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: ast.c
*Autori: xschorj00 (Jan Schoř),
*/

#include <stdio.h>
#include <stdlib.h>

#include "ast.h"


// --- Exp functions ---

ast_node* create_number_node(token_t token) {
    number_node* node = malloc(sizeof(number_node));
    if (!node) return NULL;
    node->base.type = EXP_NUMBER;
    node->token = token;

    if (token.type == TT_HEX_UINT) {
        node->value = (double)strtoul(token.rt->str, NULL, 0);
    } else {
        node->value = strtod(token.rt->str, NULL);
    }

    return (ast_node*)node;
}

ast_node* create_unary_op_node(token_t token, ast_node* exp) {
    unary_op_node* node = malloc(sizeof(unary_op_node));
    if (!node) return NULL;
    node->base.type = EXP_UNARY_OP;
    node->token = token; // this stores the specific operation
    node->exp = exp;

    return (ast_node*)node; 
}

ast_node* create_binary_op_node(token_t token, ast_node* left, ast_node* right) {
    binary_op_node* node = malloc(sizeof(binary_op_node));
    if (!node) return NULL;
    node->base.type = EXP_BINARY_OP;
    node->token = token; // this stores the specific operation
    node->left = left;
    node->right = right;

    return (ast_node*)node; 
}

ast_node* create_local_id_node(token_t token) {
    local_id_node* node = malloc(sizeof(local_id_node));
    if (!node) return NULL;
    node->base.type = EXP_LOCAL_ID;
    node->token = token;

    return (ast_node*)node;
}

ast_node* create_global_id_node(token_t token) {
    global_id_node* node = malloc(sizeof(global_id_node));
    if (!node) return NULL;
    node->base.type = EXP_GLOBAL_ID;
    node->token = token;

    return (ast_node*)node;
}

ast_node* create_bool_node(token_t token) {
    bool_node* node = malloc(sizeof(bool_node));
    if (!node) return NULL;
    node->base.type = EXP_BOOL;
    node->token = token;
    node->value = (token.type == TT_KW_TRUE);

    return (ast_node*)node;
}

ast_node* create_null_node(token_t token) {
    null_node* node = malloc(sizeof(null_node));
    if (!node) return NULL;
    node->base.type = EXP_NULL;
    node->token = token;
    return (ast_node*)node;
}

ast_node* create_type_node(token_t token) {
    type_node* node = malloc(sizeof(type_node));
    if (!node) return NULL;
    node->base.type = EXP_TYPE;
    node->token = token;
    return (ast_node*)node;
}

ast_node* create_function_call_node(local_id_node* id, ast_argument_node* args) {
    function_call_node* node = malloc(sizeof(function_call_node));
    if (!node) return NULL;
    node->base.type = EXP_FUNC_CALL;
    node->id_node = id;
    node->args_head = args;

    return (ast_node*)node;
}

ast_node* create_string_node(token_t token) {
    string_node* node = malloc(sizeof(string_node));
    if (!node) return NULL;
    node->base.type = EXP_STRING;
    node->token = token;
    return (ast_node*)node;
}

ast_node* create_ifj_call_node(token_t func_token, ast_argument_node* args) {
    ifj_call_node* node = malloc(sizeof(ifj_call_node));
    if (!node) return NULL;
    node->base.type = EXP_IFJ_CALL;
    node->func_name_token = func_token;
    node->args_head = args;

    return (ast_node*)node;
}

// --- Statement functions ---

ast_statement_node* create_program_node() {
    program_node* node = malloc(sizeof(program_node));
    if (!node) return NULL;
    node->base.type = STA_PROGRAM;
    node->base.next = NULL;
    node->start = NULL;

    return (ast_statement_node*)node;
}

ast_statement_node* create_if_node(ast_node* cond, ast_statement_node* true_b, ast_statement_node* false_b) {
    if_node* node = malloc(sizeof(if_node));
    if (!node) return NULL;
    node->base.type = STA_IF;
    node->base.next = NULL;
    node->cond = cond;
    node->true_b = true_b;
    node->false_b = false_b;

    return (ast_statement_node*)node;
}

ast_statement_node* create_return_node(ast_node* exp) {
    return_node* node = malloc(sizeof(return_node));
    if (!node) return NULL;
    node->base.type = STA_RETURN;
    node->base.next = NULL;
    node->exp = exp;

    return (ast_statement_node*)node;
}

ast_statement_node* create_while_node(ast_node* cond, ast_statement_node* block) {
    while_node* node = malloc(sizeof(while_node));
    if (!node) return NULL;
    node->base.type = STA_WHILE;
    node->base.next = NULL;
    node->cond = cond;
    node->block = block;

    return (ast_statement_node*)node;
}

ast_statement_node* create_var_node(local_id_node* id) {
    var_node* node = malloc(sizeof(var_node));
    if (!node) return NULL;
    node->base.type = STA_VAR;
    node->base.next = NULL;
    node->id_node = id;

    return (ast_statement_node*)node;
}

ast_statement_node* create_class_node(token_t name_token, ast_statement_node* block) {
    class_node* node = malloc(sizeof(class_node));
    if (!node) return NULL;
    node->base.type = STA_CLASS;
    node->base.next = NULL;
    node->name_token = name_token;
    node->block = block;

    return (ast_statement_node*)node;
}

ast_statement_node* create_function_node(token_t name, ast_param_node* params, ast_statement_node* block) {
    function_node* node = malloc(sizeof(function_node));
    if (!node) return NULL;
    node->base.type = STA_FUNC;
    node->base.next = NULL;
    node->name_token = name;
    node->params = params;
    node->block = block;

    return (ast_statement_node*)node;
}

ast_statement_node* create_getter_node(token_t name, ast_statement_node* block) {
    getter_node* node = malloc(sizeof(getter_node));
    if (!node) return NULL;
    node->base.type = STA_GETTER;
    node->base.next = NULL;
    node->name_token = name;
    node->block = block;

    return (ast_statement_node*)node;
}

ast_statement_node* create_setter_node(token_t name, local_id_node* param, ast_statement_node* block) {
    setter_node* node = malloc(sizeof(setter_node));
    if (!node) return NULL;
    node->base.type = STA_SETTER;
    node->base.next = NULL;
    node->name_token = name;
    node->param = param;
    node->block = block;

    return (ast_statement_node*)node;
}

ast_statement_node* create_expression_statement_node(ast_node* exp) {
    expression_statement_node* node = malloc(sizeof(expression_statement_node));
    if (!node) return NULL;
    node->base.type = STA_EXPRESSION_STATEMENT;
    node->base.next = NULL;
    node->exp = exp;

    return (ast_statement_node*)node;
}

ast_statement_node* create_block_node(ast_statement_node* list) {
    block_node* node = malloc(sizeof(block_node));
    if (!node) return NULL;
    node->base.type = STA_BLOCK;
    node->base.next = NULL;
    node->statement_list = list;

    return (ast_statement_node*)node;
}



// --- Other functions ---

ast_param_node* create_param_node(local_id_node* id) {
    ast_param_node* node = malloc(sizeof(ast_param_node));
    if (!node) return NULL;
    node->id = id;
    node->next = NULL;

    return node;
}

ast_argument_node* create_argument_node(ast_node* exp) {
    ast_argument_node* node = malloc(sizeof(ast_argument_node));
    if (!node) return NULL;
    node->exp = exp;
    node->next = NULL;

    return node;
}



// Free functions

void free_ast_statement(ast_statement_node* sta) {
    if (!sta) return;
    free_ast_statement(sta->next);

    switch (sta->type) {
        case STA_PROGRAM: {
            program_node* prog = (program_node*)sta;
            free_ast_statement(prog->start);
            break;
        }

        case STA_IF: {
            if_node* if_n = (if_node*)sta;
            free_ast_expression(if_n->cond);
            free_ast_statement(if_n->true_b);
            free_ast_statement(if_n->false_b);
            break;
        }

        case STA_RETURN: {
            return_node* ret = (return_node*)sta;
            free_ast_expression(ret->exp);
            break;
        }

        case STA_WHILE: {
            while_node* while_n = (while_node*)sta;
            free_ast_expression(while_n->cond);
            free_ast_statement(while_n->block);
            break;
        }

        case STA_VAR: {
            var_node* var_n = (var_node*)sta;
            free_ast_expression((ast_node*)var_n->id_node);
            break;
        }

        case STA_CLASS: {
            class_node* class_n = (class_node*)sta;
            raw_token_dispose(class_n->name_token.rt);
            free_ast_statement(class_n->block);
            break;
        }

        case STA_FUNC: {
            function_node* func_n = (function_node*)sta;
            raw_token_dispose(func_n->name_token.rt);
            free_param_list(func_n->params);
            free_ast_statement(func_n->block);
            break;
        }

        case STA_GETTER: {
            getter_node* get_n = (getter_node*)sta;
            raw_token_dispose(get_n->name_token.rt);
            free_ast_statement(get_n->block);
            break;
        }

        case STA_SETTER: {
            setter_node* set_n = (setter_node*)sta;
            raw_token_dispose(set_n->name_token.rt);
            free_ast_expression((ast_node*)set_n->param);
            free_ast_statement(set_n->block);
            break;
        }

        case STA_EXPRESSION_STATEMENT: {
            expression_statement_node* exp_sta = (expression_statement_node*)sta;
            free_ast_expression(exp_sta->exp);
            break;
        }

        case STA_BLOCK: {
            block_node* block_n = (block_node*)sta;
            free_ast_statement(block_n->statement_list);
            break;
        }
    }

    free(sta);
}


void free_ast_expression(ast_node* exp) {
    if (!exp) return;

    switch (exp->type) {

        case EXP_NUMBER: {
            number_node* num = (number_node*)exp;
            raw_token_dispose(num->token.rt);
            break;
        }

        case EXP_UNARY_OP: {
            unary_op_node* un_op = (unary_op_node*)exp;
            free_ast_expression(un_op->exp);
            raw_token_dispose(un_op->token.rt);
            break;
        }

        case EXP_BINARY_OP: {
            binary_op_node* bin_op = (binary_op_node*)exp;
            free_ast_expression(bin_op->left);
            free_ast_expression(bin_op->right);
            raw_token_dispose(bin_op->token.rt);
            break;
        }

        case EXP_LOCAL_ID: {
            local_id_node* id = (local_id_node*)exp;
            raw_token_dispose(id->token.rt);
            break;
        }

        case EXP_GLOBAL_ID: {
            global_id_node* id = (global_id_node*)exp;
            raw_token_dispose(id->token.rt);
            break;
        }

        case EXP_BOOL: {
            bool_node* bool_n = (bool_node*)exp; // prob
            raw_token_dispose(bool_n->token.rt);
            break;
        }

        case EXP_NULL: {
            null_node* null_n = (null_node*)exp; // prob
            raw_token_dispose(null_n->token.rt);
            break;
        }

        case EXP_TYPE: {
            type_node* type_n = (type_node*)exp; // prob
            raw_token_dispose(type_n->token.rt);
            break;
        }

        case EXP_FUNC_CALL: {
            function_call_node* call_n = (function_call_node*)exp;
            free_ast_expression((ast_node*)call_n->id_node);
            free_argument_list(call_n->args_head);
            break;
        }

        case EXP_STRING: {
            string_node* str_n = (string_node*)exp;
            raw_token_dispose(str_n->token.rt);
            break;
        }

        case EXP_IFJ_CALL: {
            ifj_call_node* call_n = (ifj_call_node*)exp;
            raw_token_dispose(call_n->func_name_token.rt);
            free_argument_list(call_n->args_head);
            break;
        }
    }

    free(exp);
}

void free_param_list(ast_param_node* param) {
    if (!param) return;
    free_param_list(param->next);
    free_ast_expression((ast_node*)param->id);
    free(param);
}

void free_argument_list(ast_argument_node* args) {
    if (!args) return;
    free_argument_list(args->next);
    free_ast_expression(args->exp);
    free(args);
}


void print_ast_statement(ast_statement_node* sta, int level) {
    if (!sta) return;

    for (int i = 0; i < level; i++) printf("  "); // print formating

    switch (sta->type) {
        case STA_PROGRAM: {
            printf("Program:\n");
            print_ast_statement(((program_node*)sta)->start, level + 1);
            break;
        }

        case STA_IF: {
            if_node* if_n = (if_node*)sta;
            printf("IfStatement:\n");

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Condition:\n");
            print_ast_expression(if_n->cond, level + 2);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("True Branch:\n");
            print_ast_statement(if_n->true_b, level + 2);

            if (if_n->false_b != NULL) {
                for (int i = 0; i < level+1; i++) printf("  "); // print formating
                printf("Else Branch:\n");
                print_ast_statement(if_n->false_b, level + 2);
            }
            break;
        }

        case STA_RETURN: {
            return_node* ret = (return_node*)sta;
            printf("Return:\n");
            print_ast_expression(ret->exp, level + 1);
            break;
        }

        case STA_WHILE: {
            while_node* while_n = (while_node*)sta;
            printf("WhileStatement:\n");

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Condition:\n");
            print_ast_expression(while_n->cond, level + 2);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Block:\n");
            print_ast_statement(while_n->block, level + 2);
            break;
        }

        case STA_VAR: {
            var_node* var_n = (var_node*)sta;
            printf("VarDeclaration:\n");
            print_ast_expression((ast_node*)var_n->id_node, level + 1);
            break;
        }

        case STA_CLASS: {
            class_node* class_n = (class_node*)sta;
            printf("Class (%s):\n", class_n->name_token.rt->str);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Block:\n");
            print_ast_statement(class_n->block, level + 2);
            break;
        }

        case STA_FUNC: {
            function_node* func_n = (function_node*)sta;
            printf("Function (%s):\n", func_n->name_token.rt->str);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Params:\n");
            print_param_list(func_n->params, level + 2);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Block:\n");
            print_ast_statement(func_n->block, level + 2);
            break;
        }

        case STA_GETTER: {
            getter_node* get_n = (getter_node*)sta;
            printf("Getter (%s):\n", get_n->name_token.rt->str);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Block:\n");
            print_ast_statement(get_n->block, level + 2);
            break;
        }

        case STA_SETTER: {
            setter_node* set_n = (setter_node*)sta;
            printf("Setter (%s):\n", set_n->name_token.rt->str);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Param:\n");
            print_ast_expression((ast_node*)set_n->param, level + 2);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Block:\n");
            print_ast_statement(set_n->block, level + 2);
            break;
        }

        case STA_EXPRESSION_STATEMENT: {
            expression_statement_node* exp_sta = (expression_statement_node*)sta;
            printf("ExpressionStatement:\n");
            print_ast_expression(exp_sta->exp, level + 1);
            break;
        }

        case STA_BLOCK: {
            block_node* block_n = (block_node*)sta;
            printf("Block:\n");
            print_ast_statement(block_n->statement_list, level + 1);
            break;
        }
    }
    
    print_ast_statement(sta->next, level);
}


void print_ast_expression(ast_node* exp, int level) {
    if (!exp) return;

    for (int i = 0; i < level; i++) printf("  "); // print formating

    switch (exp->type) {
        case EXP_NUMBER: {
            number_node* num = (number_node*)exp;
            printf("Number (%f)\n", num->value);
            break;
        }

        case EXP_UNARY_OP: {
            unary_op_node* un_op = (unary_op_node*)exp;
            printf("UnaryOp (%s)\n", un_op->token.rt->str);
            print_ast_expression(un_op->exp, level + 1);
            break;
        }

        case EXP_BINARY_OP: {
            binary_op_node* bin_op = (binary_op_node*)exp;
            printf("BinaryOp (%s)\n", bin_op->token.rt->str);
            print_ast_expression(bin_op->left, level+1);
            print_ast_expression(bin_op->right, level+1);
            break;
        }

        case EXP_LOCAL_ID: {
            local_id_node* id = (local_id_node*)exp;
            printf("LocalVar (%s)\n", id->token.rt->str);
            break;
        }

        case EXP_GLOBAL_ID: {
            global_id_node* id = (global_id_node*)exp;
            printf("GlobalVar (%s)\n", id->token.rt->str);
            break;
        }

        case EXP_BOOL: {
            bool_node* bool_n = (bool_node*)exp;
            printf("Bool (%s)\n", bool_n->value ? "true" : "false");
            break;
        }

        case EXP_NULL: {
            printf("null\n");
            break;
        }

        case EXP_TYPE: {
            type_node* type_n = (type_node*)exp;
            printf("Type (%s)\n", type_n->token.rt->str);
            break;
        }

        case EXP_FUNC_CALL: {
            function_call_node* call_n = (function_call_node*)exp;
            printf("FunctionCall:\n");

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Name:\n");
            print_ast_expression((ast_node*)call_n->id_node, level + 2);

            for (int i = 0; i < level+1; i++) printf("  "); // print formating
            printf("Arguments:\n");
            print_argument_list(call_n->args_head, level + 2);
            break;
        }

        case EXP_STRING: {
            string_node* str_n = (string_node*)exp;
            printf("String (\"%s\")\n", str_n->token.rt->str);
            break;
        }

        case EXP_IFJ_CALL: {
            ifj_call_node* call_n = (ifj_call_node*)exp;
            printf("IfjFunc (Ifj.%s):\n", call_n->func_name_token.rt->str);

            for (int i = 0; i < level+1; i++) printf(" "); // print formating
            printf("Arguments:\n");
            print_argument_list(call_n->args_head, level + 2);
            break;
        }
    }
}

void print_param_list(ast_param_node* param, int level) {
    if (!param) return;
    print_ast_expression((ast_node*)param->id, level);
    print_param_list(param->next, level);
}

void print_argument_list(ast_argument_node* args, int level) {
    if (!args) return;
    print_ast_expression(args->exp, level);
    print_argument_list(args->next, level);
}


