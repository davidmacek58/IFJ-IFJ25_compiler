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

// Forward declarations of generative functions

static void generate_statement(ast_statement_node_ext* node);
static char* generate_expression(ast_node_ext* exp);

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

static int tmp_counter = 0;

//Function for creating new temporary value
static char* new_tmp() {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "LF@%%tmp%d", tmp_counter++);

    char* out = malloc(strlen(buffer) + 1);
    strcpy(out, buffer);

    struct operand op[1];
    op[0].type = VAR;
    op[0].value = out;

    print_instruction("DEFVAR", 1, op);

    return out;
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

    //generates left and right and checks if ok
    char* left_side = gen_local_id(node->id_node);
    char* right_side = generate_expression(node->exp);
    if(!left_side || !right_side) {
        free(left_side);
        free(right_side);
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
    if(node == NULL){
        return NULL;
    }

    //Resolves right and left expression
    char* left_side = generate_expression(node->left);
    char* right_side = generate_expression(node->right);

    if(!left_side || !right_side){
        free(left_side);
        free(right_side);
        print_error(99);
        exit(99);
    }

    //Selects correct instuction based on token
    char* instruction = NULL;
    bool negate = false;

    switch(node->token.type){
        case TT_PLUS:
            instruction = "ADD";
            break;
        case TT_MINUS:
            instruction = "SUB";
            break;
        case TT_MUL:
            instruction = "MUL";
            break;
        case TT_DIV:
            instruction = "DIV";
            break;
        case TT_EQUAL:
            instruction ="EQ";
            break;
        case TT_GREATER:
            instruction = "GT";
            break;
        case TT_LESSER:
            instruction = "LT";
            break;
        case TT_AND:
            instruction = "AND";
            break;
        case TT_OR:
            instruction = "OR";
            break;
        case TT_NOT_EQUAL:
            instruction = "EQ";
            negate = true;
            break;  
        case TT_GREATER_EQ:
            instruction = "LT";
            negate = true;
            break;
        case TT_LESSER_EQ:
            instruction = "GT";
            negate = true;
            break;

        default:
        free(left_side);
        free(right_side);
        print_error(99);
        exit(99);

    }

    char* tmp = new_tmp();

    struct operand op[3];
    op[0].type = VAR;
    op[0].value = tmp;

    op[1].type = SYM;
    op[1].value = left_side;

    op[2].type = SYM;
    op[2].value = right_side;
    
    print_instruction(instruction, 3, op);

    if(negate == true){
        struct operand negop[2];

        negop[0].type = VAR;
        negop[0].value = tmp;
        
        negop[1].type = SYM;
        negop[1].value = tmp;

        print_instruction("NOT", 2, negop);
    }

    free(left_side);
    free(right_side);

    return tmp;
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
    if(node == NULL){
        return NULL;
    }

    char *operand = generate_expression(node->operand);

    if(operand == NULL){
        print_error(99);
        exit(99);
    }

    if(node->token.type != TT_NOT){
        free(operand);
        print_error(99);
        exit(99);
    }

    char* result = new_tmp();

    struct operand op[2];

    op[0].type = VAR;
    op[0].value = result;

    op[1].type = SYM;
    op[1].value = operand;

    print_instruction("NOT", 2, op);

    free(operand);
    return result;
}

static char* gen_paren(paren_node_ext* node){
    return generate_expression(node->inner);
}