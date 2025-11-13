/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: generator.c
*Autori: xzlucto00 (Tomáš Žluč),
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "generator.h"
#include "ast-ext.h"
#include "instruction_table.h"
#include "symtable.h"

// Forward declarations of generative functions

static void gen_assignment(assignment_node_ext* node);
static void gen_if(if_node_ext* node);
static void gen_return(return_node_ext* node);
static void gen_if_elseif_else(if_elseif_else_node_ext* node);
static void gen_block_oneline(block_oneline_node_ext* node);

static char* gen_binary_op(binary_op_node_ext* node);
static char* gen_number(number_node_ext* node);
static char* gen_local_id(local_id_node_ext* node);
static char* gen_bool_literal(bool_literal_node_ext* node);
static char* gen_unary_op(unary_op_node_ext* node);
static char* gen_paren(paren_node_ext* node);


/*
* ======================
* 1. Initialitation
* ======================
*/

static int label_counter = 0;
static int new_label(){
    return label_counter++;
}


void generator_init(){
    fprintf(stdout, ".IFJcode25 \n");
    fprintf(stdout, "# ---- start of generated code ---- \n");
    return;
}

void generator_finalize(){
    fprintf(stdout, "# ---- end of generated code ---- \n");
    return;
}

void generate_program(program_node_ext* program){
    
    if(program == NULL){
        return;
    }

    generator_init();

    ast_statement_node_ext* current_statement = program->start;

    while(current_statement != NULL){
        generate_statement(current_statement);
        current_statement = current_statement->next;
    }

    generator_finalize();
    
    return;
}

/*
* ======================
* 2. Dispatcher
* ======================
*/

static void generate_statement(ast_statement_node_ext* node){

    switch (node->type){
        case STA_ASSIGNMENT:
            gen_assignment((assignment_node_ext*) node);
            return;
        case STA_IF:
            gen_if((if_node_ext*) node);
            return;
        case STA_RETURN:
            gen_return((return_node_ext*) node);
            return;
        case STA_IF_ELSEIF_ELSE:
            gen_if_elseif_else((if_elseif_else_node_ext*) node);
            return;
        case STA_BLOCK_ONELINE:
            gen_block_oneline((block_oneline_node_ext*) node);
            return;
        case STA_PROGRAM:
            break;
        default:
            return;
    }
    
}

static char* generate_expression(ast_node_ext* exp){
    switch(exp->type){
        case EXP_NUMBER:
            return gen_number((number_node_ext*) exp);
        case EXP_BINARY_OP:
            return gen_binary_op((binary_op_node_ext*) exp);
        case EXP_LOCAL_ID:
            return gen_local_id((local_id_node_ext*) exp);
        case EXP_BOOL_LITERAL:
            return gen_bool_literal((bool_literal_node_ext*) exp);
        case EXP_UNARY_OP:
            return gen_unary_op((unary_op_node_ext*) exp);
        case EXP_PAREN:
            return gen_paren((paren_node_ext*) exp);
        default:
            return NULL;
    }
}

/*
* ======================
* 3. Emiter
* ======================
*/


//Statement genereting functions
static void gen_assignment(assignment_node_ext* node){

}

static void gen_if(if_node_ext* node){

}

static void gen_return(return_node_ext* node){

}

static void gen_if_elseif_else(if_elseif_else_node_ext* node){

}

static void gen_block_oneline(block_oneline_node_ext* node){

}


//Expression genereting functions

static char* gen_binary_op(binary_op_node_ext* node){

}

static char* gen_number(number_node_ext* node){

}

static char* gen_local_id(local_id_node_ext* node){

}

static char* gen_bool_literal(bool_literal_node_ext* node){

} 

static char* gen_unary_op(unary_op_node_ext* node){

}

static char* gen_paren(paren_node_ext* node){
    return generate_expression(node->inner);
}