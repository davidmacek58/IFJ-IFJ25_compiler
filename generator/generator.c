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

//Note - any space allocated in gen_expression fuctions needs to be removed 
//by its caller - some gen_statement function
static void gen_assignment(assignment_node_ext* node){
    if(node == NULL || node->id_node == NULL){
        print_error(99);
        exit(99);
    }

    //generates left side
    char* left_side = gen_local_id(node->id_node);
    if(left_side == NULL) {
        print_error(99);
        exit(99);
    }

    //generates right side
    char* right_side = generate_expression(node->exp);
    if(right_side == NULL){
        free(left_side);
        print_error(99);
        exit(99);
    }

    struct operand ops[2];
    ops[0].type = VAR;
    ops[0].value = left_side;

    ops[1].type = SYM;
    ops[1].value = right_side;

    print_instruction("MOVE", 2, ops);

    free(left_side);
    free(right_side);

    return;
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

//Function which takes a number node and generates int@/float@ expression, ready for ifjcode output
static char* gen_number(number_node_ext* node){
    if(node == NULL){
        return NULL;
    }

    double value = node->value;
    double intpart;

    //Decides if the value is int or float
    if(modf(value, &intpart) == 0.0){

        long long int_value = (long long) intpart;

        //Finds length of the final string, then allocates memory for it
        int allocSpace = snprintf(NULL, 0, "int@%lld", int_value);
        //snprintf returns the string length without the "\0" character
        //space for character needs to be added manually
        char* output = malloc((size_t) allocSpace + 1);

        if(!output){
            return NULL;
        }

        snprintf(output, (size_t)allocSpace+1, "int@%lld", int_value);
        return output;
    }
    else{

        int allocSpace = snprintf(NULL, 0, "float@%a", value);
        char* output = malloc((size_t)allocSpace + 1);

        if(!output){
            return NULL;
        }

        snprintf(output, (size_t)allocSpace+1, "float@%a", value);

        return output;
    }
}

//Function which takes local id node and generates local id expression, ready for ifjcode output
static char* gen_local_id(local_id_node_ext* node){
    //Prevents null pointer error, returns nil@nil 
    if(node == NULL || node->sym_entry == NULL || node->sym_entry->name == NULL){
        char *nil_return = malloc(8);
        if (!nil_return) return NULL;
        memcpy(nil_return, "nil@nil", 8);
        return nil_return;
    }

    const char* name = node->sym_entry->name;
    const char* prefix;

    switch(node->sym_entry->item_type){
        case ST_GLOBAL_VAR:
            prefix = "GF@";
            break;
        case ST_LOCAL_VAR:
        case ST_FUNCT_PARAM:
            prefix = "LF@";
            break;
        default:
            prefix = "GF@";
    }

    size_t prefix_len = strlen(prefix);
    size_t name_len = strlen(name);

    char* out = malloc(name_len + prefix_len + 1);
    if(!out){
        return NULL;
    }

    memcpy(out, prefix, prefix_len);
    memcpy(out + prefix_len, name, name_len);
    out[prefix_len + name_len] = '\0';

    return out;
}


//Function which takes bool literal node and generates bool@ expression, ready for ifjcode output
static char* gen_bool_literal(bool_literal_node_ext* node){
    if(node == NULL){
        return NULL;
    }

    bool value = node->value;

    if(value == true){
        int allocLength = snprintf(NULL, 0, "bool@true");
        char* output = malloc((size_t)allocLength + 1);

        if(!output){
            return NULL;
        }

        snprintf(output, (size_t)allocLength + 1, "bool@true");
        return output;
    }
    else{
        int allocLength = snprintf(NULL, 0, "bool@false");
        char* output = malloc((size_t)allocLength + 1);

        if(!output){
            return NULL;
        }

        snprintf(output, (size_t)allocLength+1, "bool@false");
        return output;
    }

} 

static char* gen_unary_op(unary_op_node_ext* node){

}

static char* gen_paren(paren_node_ext* node){
    return generate_expression(node->inner);
}