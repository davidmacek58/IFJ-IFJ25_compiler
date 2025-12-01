/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: ast-ext.c
*Autori: xkolaca00 (Adam Koláček),
*/

#include "ast_ext.h"
#include "semantic_analyzer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Helper Functions ---

// Vlastní implementace strdup (protože není v C99 standardu)
static char* my_strdup(const char* s) {
    if (s == NULL) return NULL;
    size_t len = strlen(s) + 1;
    char* new_s = malloc(len);
    if (new_s == NULL) return NULL;
    return (char*)memcpy(new_s, s, len);
}

// POZNÁMKA: Funkci raw_token_dispose jsme zde odstranili, 
// protože je již definovaná v scanner.c a deklarovaná v scanner.h.

// --- Expression node creation functions ---

ast_node_ext* create_number_node_ext(token_t token)
{
    number_node_ext* node = malloc(sizeof(number_node_ext));
    node->base.type = EXP_NUMBER_EXT;
    node->token = token;

    if (token.rt && token.rt->str) {
        if (token.type == TT_HEX_UINT) {
            node->value = (double)strtoul(token.rt->str, NULL, 0);
        } else {
            node->value = strtod(token.rt->str, NULL);
        }
    } else {
        node->value = 0.0;
    }

    return (ast_node_ext*)node;
}

ast_node_ext* create_unary_op_node_ext(token_t token, ast_node_ext* operand) {
    unary_op_node_ext* node = malloc(sizeof(unary_op_node_ext));
    node->base.type = EXP_UNARY_OP_EXT;
    node->token = token;
    node->operand = operand;

    return (ast_node_ext*)node; 
}

ast_node_ext* create_binary_op_node_ext(token_t token, ast_node_ext* left, ast_node_ext* right) {
    binary_op_node_ext* node = malloc(sizeof(binary_op_node_ext));
    node->base.type = EXP_BINARY_OP_EXT;
    node->token = token; 
    node->left = left;
    node->right = right;

    return (ast_node_ext*)node; 
}


ast_node_ext* create_local_id_node_ext(token_t token, ST_data* sym_entry) {
    local_id_node_ext* node = malloc(sizeof(local_id_node_ext));
    node->base.type = EXP_LOCAL_ID_EXT;
    node->token = token;
    node->sym_entry = sym_entry;
    return (ast_node_ext*)node;
}


ast_node_ext* create_global_id_node_ext(token_t token, ST_data* sym_entry) {
    global_id_node_ext* node = malloc(sizeof(global_id_node_ext));
    node->base.type = EXP_GLOBAL_ID_EXT;
    node->token = token;
    node->sym_entry = sym_entry;
    return (ast_node_ext*)node;
}


ast_node_ext* create_bool_node_ext(token_t token, bool value) {
    bool_node_ext* node = malloc(sizeof(bool_node_ext));
    node->base.type = EXP_BOOL_EXT;
    node->token = token;
    node->value = value; 
    return (ast_node_ext*)node;
}


ast_node_ext* create_paren_node_ext(ast_node_ext* inner) {
    paren_node_ext* node = malloc(sizeof(paren_node_ext));
    node->base.type = EXP_PAREN_EXT;
    node->inner = inner;
    return (ast_node_ext*)node;
}

ast_node_ext* create_null_node_ext(token_t token) {
    null_node_ext* node = malloc(sizeof(null_node_ext));
    node->base.type = EXP_NULL_EXT;
    node->token = token;
    return (ast_node_ext*)node;
}


ast_node_ext* create_type_node_ext(token_t token, ST_data* sym_entry) {
    type_node_ext* node = malloc(sizeof(type_node_ext));
    node->base.type = EXP_TYPE_EXT;
    node->token = token;
    node->sym_entry = sym_entry;
    return (ast_node_ext*)node;
}


ast_param_node_ext* create_param_node_ext(local_id_node_ext* id) {
    ast_param_node_ext* node = malloc(sizeof(ast_param_node_ext));
    node->id = id;
    node->next = NULL;
    return node;
}


ast_argument_node_ext* create_argument_node_ext(ast_node_ext* exp) {
    ast_argument_node_ext* node = malloc(sizeof(ast_argument_node_ext));
    node->exp = exp;
    node->next = NULL;
    return node;
}


ast_node_ext* create_string_node_ext(token_t token) {
    string_node_ext* node = malloc(sizeof(string_node_ext));
    node->base.type = EXP_STRING_EXT;
    node->token = token;
    node->str = NULL;
    if (token.rt && token.rt->str) {
        node->str = my_strdup(token.rt->str);
    }
    return (ast_node_ext*)node;
}


ast_node_ext* create_function_call_node_ext(local_id_node_ext* id, ast_argument_node_ext* args) {
    function_call_node_ext* node = malloc(sizeof(function_call_node_ext));
    node->base.type = EXP_FUNC_CALL_EXT;
    node->id_node = id;
    node->args_head = args;
    node->sym_entry = NULL;
    return (ast_node_ext*)node;
}


ast_node_ext* create_ifj_call_node_ext(token_t func_token, ast_argument_node_ext* args) {
    ifj_call_node_ext* node = malloc(sizeof(ifj_call_node_ext));
    node->base.type = EXP_IFJ_CALL_EXT;
    node->func_name_token = func_token;
    node->args_head = args;
    node->builtin_info = NULL;
    return (ast_node_ext*)node;
}



// --- Statement node creation functions ---
ast_statement_node_ext* create_program_node_ext() {
    program_node_ext* node = malloc(sizeof(program_node_ext));
    node->base.type = STA_PROGRAM_EXT;
    node->base.next = NULL;
    node->start = NULL;
    // symtable_init(&node->symtab); 
    return (ast_statement_node_ext*)node;
}


ast_statement_node_ext* create_if_node_ext(ast_node_ext* cond, ast_statement_node_ext* true_b, ast_statement_node_ext* false_b) {
    if_node_ext* node = malloc(sizeof(if_node_ext));
    node->base.type = STA_IF_EXT;
    node->base.next = NULL;
    node->cond = cond;
    node->true_b = true_b;
    node->false_b = false_b;
    symtable_init(&node->symtab);
    return (ast_statement_node_ext*)node;
}

ast_statement_node_ext* create_return_node_ext(ast_node_ext* exp) {
    return_node_ext* node = malloc(sizeof(return_node_ext));
    node->base.type = STA_RETURN_EXT;
    node->base.next = NULL;
    node->exp = exp;

    return (ast_statement_node_ext*)node;
}


ast_statement_node_ext* create_block_oneline_node_ext(ast_node_ext* expr) {
    block_oneline_node_ext* node = malloc(sizeof(block_oneline_node_ext));
    node->base.type = STA_BLOCK_ONELINE_EXT;
    node->base.next = NULL;
    node->expr = expr;
    symtable_init(&node->symtab);
    return (ast_statement_node_ext*)node;
}


ast_statement_node_ext* create_while_node_ext(ast_node_ext* cond, ast_statement_node_ext* block) {
    while_node_ext* node = malloc(sizeof(while_node_ext));
    node->base.type = STA_WHILE_EXT;
    node->base.next = NULL;
    node->cond = cond;
    node->block = block;
    symtable_init(&node->symtab);
    return (ast_statement_node_ext*)node;
}


ast_statement_node_ext* create_var_node_ext(local_id_node_ext* id_node, type_node_ext* type) {
    var_decl_node_ext* node = malloc(sizeof(var_decl_node_ext));
    node->base.type = STA_VAR_EXT;
    node->base.next = NULL;
    node->id_node = id_node;
    node->type = type;
    return (ast_statement_node_ext*)node;
}


ast_statement_node_ext* create_class_node_ext(token_t name_token, ast_statement_node_ext* block) {
    class_node_ext* node = malloc(sizeof(class_node_ext));
    node->base.type = STA_CLASS_EXT;
    node->base.next = NULL;
    node->name_token = name_token;
    node->block = block;
    symtable_init(&node->symtab);
    return (ast_statement_node_ext*)node;
}


ast_statement_node_ext* create_function_node_ext(token_t name_token, ast_param_node_ext* params, ast_statement_node_ext* block) {
    function_node_ext* node = malloc(sizeof(function_node_ext));
    node->base.type = STA_FUNC_EXT;
    node->base.next = NULL;
    node->name_token = name_token;
    node->params = params;
    node->block = block;
    node->sym_entry = NULL;
    symtable_init(&node->symtab);
    return (ast_statement_node_ext*)node;
}


ast_statement_node_ext* create_getter_node_ext(token_t name_token, ast_statement_node_ext* block) {
    getter_node_ext* node = malloc(sizeof(getter_node_ext));
    node->base.type = STA_GETTER_EXT;
    node->base.next = NULL;
    node->name_token = name_token;
    node->block = block;
    node->sym_entry = NULL;
    symtable_init(&node->symtab);
    return (ast_statement_node_ext*)node;
}

ast_statement_node_ext* create_setter_node_ext(token_t name_token, ast_param_node_ext* param, ast_statement_node_ext* block) {
    setter_node_ext* node = malloc(sizeof(setter_node_ext));
    node->base.type = STA_SETTER_EXT;
    node->base.next = NULL;
    node->name_token = name_token;
    node->param = param;
    node->block = block;
    node->sym_entry = NULL;
    symtable_init(&node->symtab);
    return (ast_statement_node_ext*)node;
}


ast_statement_node_ext* create_expression_statement_node_ext(ast_node_ext* exp) {
    expression_statement_node_ext* node = malloc(sizeof(expression_statement_node_ext));
    node->base.type = STA_EXPRESSION_STATEMENT_EXT;
    node->base.next = NULL;
    node->exp = exp;
    return (ast_statement_node_ext*)node;
}

ast_statement_node_ext* create_block_node_ext(ast_statement_node_ext* list) {
    block_node_ext* node = malloc(sizeof(block_node_ext));
    node->base.type = STA_BLOCK_EXT;
    node->base.next = NULL;
    node->statement_list = list;
    symtable_init(&node->symtab);
    return (ast_statement_node_ext*)node;
}

ast_statement_node_ext* create_assignment_node_ext(local_id_node_ext* id_node, ast_node_ext* expr) {
    assignment_node_ext* node = malloc(sizeof(assignment_node_ext));
    node->base.type = STA_ASSIGNMENT_EXT;
    node->base.next = NULL;
    node->id_node = id_node;
    node->expr = expr;
    return (ast_statement_node_ext*)node;
}


// --- AST free functions ---
void free_ast_expression_ext(ast_node_ext* exp) {
    if (!exp) return;

    switch (exp->type) {

        case EXP_NUMBER_EXT: {
            number_node_ext* num = (number_node_ext*)exp;
            //raw_token_dispose(num->token.rt);
            break;
        }

        case EXP_UNARY_OP_EXT: {
            unary_op_node_ext* un_op = (unary_op_node_ext*)exp;
            free_ast_expression_ext(un_op->operand);
            //raw_token_dispose(un_op->token.rt);
            break;
        }

        case EXP_BINARY_OP_EXT: {
            binary_op_node_ext* bin_op = (binary_op_node_ext*)exp;
            free_ast_expression_ext(bin_op->left);
            free_ast_expression_ext(bin_op->right);
            //raw_token_dispose(bin_op->token.rt);
            break;
        }

        case EXP_LOCAL_ID_EXT: {
            local_id_node_ext* id = (local_id_node_ext*)exp;
            //raw_token_dispose(id->token.rt);
            break;
        }

        case EXP_GLOBAL_ID_EXT: {
            global_id_node_ext* id = (global_id_node_ext*)exp;
            //raw_token_dispose(id->token.rt);
            break;
        }

        case EXP_BOOL_EXT: {
            bool_node_ext* bool_n = (bool_node_ext*)exp;
            //raw_token_dispose(bool_n->token.rt);
            break;
        }

        case EXP_NULL_EXT: {
            null_node_ext* null_n = (null_node_ext*)exp;
            //raw_token_dispose(null_n->token.rt);
            break;
        }

        case EXP_TYPE_EXT: {
            type_node_ext* type_n = (type_node_ext*)exp;
            //raw_token_dispose(type_n->token.rt);
            break;
        }

        case EXP_FUNC_CALL_EXT: {
            function_call_node_ext* call_n = (function_call_node_ext*)exp;
            if (call_n->id_node) free_ast_expression_ext((ast_node_ext*)call_n->id_node);
            
            // Uvolnění seznamu argumentů
            ast_argument_node_ext* a = call_n->args_head;
            while (a) {
                ast_argument_node_ext* next = a->next;
                free_ast_expression_ext(a->exp);
                free(a);
                a = next;
            }
            break;
        }

        case EXP_STRING_EXT: {
            string_node_ext* str_n = (string_node_ext*)exp;
            //raw_token_dispose(str_n->token.rt);
            if (str_n->str) free(str_n->str);
            break;
        }

        case EXP_IFJ_CALL_EXT: {
            ifj_call_node_ext* call_n = (ifj_call_node_ext*)exp;
            //raw_token_dispose(call_n->func_name_token.rt);
            ast_argument_node_ext* a = call_n->args_head;
            while (a) {
                ast_argument_node_ext* next = a->next;
                free_ast_expression_ext(a->exp);
                free(a);
                a = next;
            }
            break;
        }

        case EXP_PAREN_EXT: {
            paren_node_ext* p = (paren_node_ext*)exp;
            free_ast_expression_ext(p->inner);
            break;
        }
    }

    free(exp);
}


void free_ast_statement_ext(ast_statement_node_ext* sta) {
    if (!sta) return;
    free_ast_statement_ext(sta->next);

    switch (sta->type) {
        case STA_PROGRAM_EXT: {
            program_node_ext* prog = (program_node_ext*)sta;
            free_ast_statement_ext((ast_statement_node_ext*)prog->start);
            symtable_dispose(&prog->symtab);
            break;
        }

        case STA_IF_EXT: {
            if_node_ext* if_n = (if_node_ext*)sta;
            free_ast_expression_ext(if_n->cond);
            free_ast_statement_ext(if_n->true_b);
            free_ast_statement_ext(if_n->false_b);
            symtable_dispose(&if_n->symtab);
            break;
        }

        case STA_RETURN_EXT: {
            return_node_ext* ret = (return_node_ext*)sta;
            free_ast_expression_ext(ret->exp);
            break;
        }

        case STA_WHILE_EXT: {
            while_node_ext* while_n = (while_node_ext*)sta;
            free_ast_expression_ext(while_n->cond);
            free_ast_statement_ext(while_n->block);
            symtable_dispose(&while_n->symtab);
            break;
        }

        case STA_VAR_EXT: {
            var_decl_node_ext* var_n = (var_decl_node_ext*)sta;
            if (var_n->id_node) free_ast_expression_ext((ast_node_ext*)var_n->id_node);
            if (var_n->type) free_ast_expression_ext((ast_node_ext*)var_n->type);
            break;
        }

        case STA_CLASS_EXT: {
            class_node_ext* cls = (class_node_ext*)sta;
            //raw_token_dispose(cls->name_token.rt);
            free_ast_statement_ext(cls->block);
            symtable_dispose(&cls->symtab);
            break;
        }

        case STA_FUNC_EXT: {
            function_node_ext* func = (function_node_ext*)sta;
            //raw_token_dispose(func->name_token.rt);
            // params
            ast_param_node_ext* p = func->params;
            while (p) {
                ast_param_node_ext* next = p->next;
                if (p->id) free_ast_expression_ext((ast_node_ext*)p->id);
                free(p);
                p = next;
            }
            free_ast_statement_ext(func->block);
            symtable_dispose(&func->symtab);
            break;
        }

        case STA_GETTER_EXT: {
            getter_node_ext* g = (getter_node_ext*)sta;
            //raw_token_dispose(g->name_token.rt);
            free_ast_statement_ext(g->block);
            symtable_dispose(&g->symtab);
            break;
        }

        case STA_SETTER_EXT: {
            setter_node_ext* s = (setter_node_ext*)sta;
            //raw_token_dispose(s->name_token.rt);
            // param list
            ast_param_node_ext* p = s->param;
            while (p) {
                ast_param_node_ext* next = p->next;
                if (p->id) free_ast_expression_ext((ast_node_ext*)p->id);
                free(p);
                p = next;
            }
            free_ast_statement_ext(s->block);
            symtable_dispose(&s->symtab);
            break;
        }

        case STA_EXPRESSION_STATEMENT_EXT: {
            expression_statement_node_ext* e = (expression_statement_node_ext*)sta;
            free_ast_expression_ext(e->exp);
            break;
        }

        case STA_BLOCK_EXT: {
            block_node_ext* b = (block_node_ext*)sta;
            free_ast_statement_ext(b->statement_list);
            symtable_dispose(&b->symtab);
            break;
        }

        case STA_BLOCK_ONELINE_EXT: {
            block_oneline_node_ext* bo = (block_oneline_node_ext*)sta;
            free_ast_expression_ext(bo->expr);
            symtable_dispose(&bo->symtab);
            break;
        }

        case STA_ASSIGNMENT_EXT: {
            assignment_node_ext* an = (assignment_node_ext*)sta;
            if (an->id_node) free_ast_expression_ext((ast_node_ext*)an->id_node);
            free_ast_expression_ext(an->expr);
            break;
        }
    }

    free(sta);
}

// --- AST print functions ---
void print_ast_expression_ext(ast_node_ext* exp, int level) {
    if (!exp) return;

    for (int i = 0; i < level; i++) printf("  ");

    switch (exp->type) {
        case EXP_NUMBER_EXT: {
            number_node_ext* num = (number_node_ext*)exp;
            printf("Number (%f)\n", num->value);
            break;
        }

        case EXP_UNARY_OP_EXT: {
            unary_op_node_ext* un_op = (unary_op_node_ext*)exp;
            printf("UnaryOp (%s)\n", un_op->token.rt ? un_op->token.rt->str : "?");
            print_ast_expression_ext(un_op->operand, level + 1);
            break;
        }

        case EXP_BINARY_OP_EXT: {
            binary_op_node_ext* bin_op = (binary_op_node_ext*)exp;
            printf("BinaryOp (%s)\n", bin_op->token.rt ? bin_op->token.rt->str : "?");
            print_ast_expression_ext(bin_op->left, level+1);
            print_ast_expression_ext(bin_op->right, level+1);
            break;
        }

        case EXP_LOCAL_ID_EXT: {
            local_id_node_ext* id = (local_id_node_ext*)exp;
            printf("LocalVar (%s)\n", id->token.rt ? id->token.rt->str : "?");
            break;
        }

        case EXP_GLOBAL_ID_EXT: {
            global_id_node_ext* id = (global_id_node_ext*)exp;
            printf("GlobalVar (%s)\n", id->token.rt ? id->token.rt->str : "?");
            break;
        }

        case EXP_BOOL_EXT: {
            bool_node_ext* bool_n = (bool_node_ext*)exp;
            printf("Bool (%s)\n", bool_n->value ? "true" : "false");
            break;
        }

        case EXP_NULL_EXT: {
            printf("null\n");
            break;
        }

        case EXP_TYPE_EXT: {
            type_node_ext* type_n = (type_node_ext*)exp;
            printf("Type (%s)\n", type_n->token.rt ? type_n->token.rt->str : "?");
            break;
        }

        case EXP_FUNC_CALL_EXT: {
            function_call_node_ext* call_n = (function_call_node_ext*)exp;
            printf("FunctionCall:\n");
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Name:\n");
            if (call_n->id_node) print_ast_expression_ext((ast_node_ext*)call_n->id_node, level + 2);
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Arguments:\n");
            ast_argument_node_ext* a = call_n->args_head;
            while (a) {
                print_ast_expression_ext(a->exp, level+2);
                a = a->next;
            }
            break;
        }

        case EXP_STRING_EXT: {
            string_node_ext* str_n = (string_node_ext*)exp;
            printf("String (\"%s\")\n", str_n->token.rt ? str_n->token.rt->str : "?");
            break;
        }

        case EXP_IFJ_CALL_EXT: {
            ifj_call_node_ext* call_n = (ifj_call_node_ext*)exp;
            printf("IfjFunc (Ifj.%s):\n", call_n->func_name_token.rt ? call_n->func_name_token.rt->str : "?");
            ast_argument_node_ext* a = call_n->args_head;
            while (a) {
                print_ast_expression_ext(a->exp, level+2);
                a = a->next;
            }
            break;
        }

        case EXP_PAREN_EXT: {
            paren_node_ext* p = (paren_node_ext*)exp;
            printf("Paren:\n");
            print_ast_expression_ext(p->inner, level+1);
            break;
        }
    }
}

void print_ast_statement_ext(ast_statement_node_ext* sta, int level) {
    if (!sta) return;

    for (int i = 0; i < level; i++) printf("  ");

    switch (sta->type) {
        case STA_PROGRAM_EXT: {
            program_node_ext* prog = (program_node_ext*)sta;
            printf("Program:\n");
            print_ast_statement_ext((ast_statement_node_ext*)prog->start, level + 1);
            break;
        }

        case STA_IF_EXT: {
            if_node_ext* if_n = (if_node_ext*)sta;
            printf("IfStatement:\n");
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Condition:\n");
            print_ast_expression_ext(if_n->cond, level + 2);
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("True Branch:\n");
            print_ast_statement_ext(if_n->true_b, level + 2);
            if (if_n->false_b) {
                for (int i = 0; i < level+1; i++) printf("  ");
                printf("Else Branch:\n");
                print_ast_statement_ext(if_n->false_b, level + 2);
            }
            break;
        }

        case STA_RETURN_EXT: {
            return_node_ext* ret = (return_node_ext*)sta;
            printf("Return:\n");
            print_ast_expression_ext(ret->exp, level + 1);
            break;
        }

        case STA_WHILE_EXT: {
            while_node_ext* while_n = (while_node_ext*)sta;
            printf("WhileStatement:\n");
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Condition:\n");
            print_ast_expression_ext(while_n->cond, level + 2);
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Block:\n");
            print_ast_statement_ext(while_n->block, level + 2);
            break;
        }

        case STA_VAR_EXT: {
            var_decl_node_ext* var_n = (var_decl_node_ext*)sta;
            printf("VarDeclaration:\n");
            print_ast_expression_ext((ast_node_ext*)var_n->id_node, level + 1);
            break;
        }

        case STA_CLASS_EXT: {
            class_node_ext* class_n = (class_node_ext*)sta;
            printf("Class (%s):\n", class_n->name_token.rt ? class_n->name_token.rt->str : "?");
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Block:\n");
            print_ast_statement_ext(class_n->block, level + 2);
            break;
        }

        case STA_FUNC_EXT: {
            function_node_ext* func_n = (function_node_ext*)sta;
            printf("Function (%s):\n", func_n->name_token.rt ? func_n->name_token.rt->str : "?");
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Params:\n");
            ast_param_node_ext* p = func_n->params;
            while (p) {
                print_ast_expression_ext((ast_node_ext*)p->id, level + 2);
                p = p->next;
            }
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Block:\n");
            print_ast_statement_ext(func_n->block, level + 2);
            break;
        }

        case STA_GETTER_EXT: {
            getter_node_ext* g = (getter_node_ext*)sta;
            printf("Getter (%s):\n", g->name_token.rt ? g->name_token.rt->str : "?");
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Block:\n");
            print_ast_statement_ext(g->block, level + 2);
            break;
        }

        case STA_SETTER_EXT: {
            setter_node_ext* s = (setter_node_ext*)sta;
            printf("Setter (%s):\n", s->name_token.rt ? s->name_token.rt->str : "?");
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Param:\n");
            ast_param_node_ext* pp = s->param;
            while (pp) {
                print_ast_expression_ext((ast_node_ext*)pp->id, level + 2);
                pp = pp->next;
            }
            for (int i = 0; i < level+1; i++) printf("  ");
            printf("Block:\n");
            print_ast_statement_ext(s->block, level + 2);
            break;
        }

        case STA_EXPRESSION_STATEMENT_EXT: {
            expression_statement_node_ext* es = (expression_statement_node_ext*)sta;
            printf("ExpressionStatement:\n");
            print_ast_expression_ext(es->exp, level + 1);
            break;
        }

        case STA_BLOCK_EXT: {
            block_node_ext* b = (block_node_ext*)sta;
            printf("Block:\n");
            print_ast_statement_ext(b->statement_list, level + 1);
            break;
        }

        case STA_BLOCK_ONELINE_EXT: {
            block_oneline_node_ext* bo = (block_oneline_node_ext*)sta;
            printf("BlockOneLine:\n");
            print_ast_expression_ext(bo->expr, level + 1);
            break;
        }

        case STA_ASSIGNMENT_EXT: {
            assignment_node_ext* an = (assignment_node_ext*)sta;
            printf("Assignment:\n");
            print_ast_expression_ext((ast_node_ext*)an->id_node, level + 1);
            print_ast_expression_ext(an->expr, level + 1);
            break;
        }
    }

    // next in sequence
    print_ast_statement_ext(sta->next, level);
}