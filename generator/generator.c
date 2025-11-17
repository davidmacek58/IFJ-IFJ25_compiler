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

static void gen_while(while_node_ext* node);
static void gen_var_decl(var_decl_node_ext* node);
static void gen_function(function_node_ext* node);
static void gen_getter(getter_node_ext* node);
static void gen_setter(setter_node_ext* node);

static char* gen_binary_op(binary_op_node_ext* node);
static char* gen_number(number_node_ext* node);
static char* gen_local_id(local_id_node_ext* node);
static char* gen_bool(bool_node_ext* node);
static char* gen_null(null_node_ext* node);
static char* gen_type(type_node_ext* node);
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
        case STA_WHILE:
            gen_while((while_node_ext*) node);
            return;
        case STA_VAR:
            gen_var_decl((var_decl_node_ext*) node);
            return;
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
        case EXP_BOOL:
            return gen_bool((bool_node_ext*) exp);
        case EXP_NULL:
            return gen_null((null_node_ext*) exp);
        case EXP_UNARY_OP:
            return gen_unary_op((unary_op_node_ext*) exp);
        case EXP_PAREN:
            return gen_paren((paren_node_ext*) exp);
        case EXP_TYPE:
            print_error(99);
            exit(99);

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
    if(node == NULL || node->cond == NULL){
        print_error(99);
        exit(99);
    }

    //resolve condition
    char* cond_value = generate_expression(node->cond);
    if(!cond_value){
        print_error(99);
        exit(99);
    }

    //Create labels for else case if exists, and end
    int id = new_label();

    char else_label[32];
    char end_label[32];

    snprintf(else_label, sizeof(else_label), "$ELSEIF%d", id);
    snprintf(end_label, sizeof(end_label), "$IFEND%d", id);

    //Prints jump if eq. Will jump, if the condition resolved in false, wont otherwise
    struct operand jump_ops[3];
    jump_ops[0].type = LABEL;
    jump_ops[0].value = else_label;

    jump_ops[1].type = SYM;
    jump_ops[1].value = cond_value;

    jump_ops[2].type = SYM;
    jump_ops[2].value = "bool@false";

    print_instruction("JUMPIFEQ", 3, jump_ops);

    free(cond_value);

    //Generates a statement of the if part
    if (node->true_b != NULL) {
        generate_statement(node->true_b);
    }

    //If else statement exists, writes statement to jump to the end after the if
    if (node->false_b != NULL) {
        struct operand jend[1];
        jend[0].type = LABEL;
        jend[0].value = end_label;
        print_instruction("JUMP", 1, jend);
    }

    struct operand lbl_else[1];
    lbl_else[0].type = LABEL;
    lbl_else[0].value = else_label;
    print_instruction("LABEL", 1, lbl_else);


    //If exists, generates a statement of the else part
    if (node->false_b != NULL) {
        generate_statement(node->false_b);

        struct operand lbl_end[1];
        lbl_end[0].type = LABEL;
        lbl_end[0].value = end_label;
        print_instruction("LABEL", 1, lbl_end);
    }

    return;
}

static void gen_if_elseif_else(if_elseif_else_node_ext* node){
    if(node == NULL || node->cond == NULL){
        print_error(99);
        exit(99);
    }

    //resolve condition
    char* cond_value = generate_expression(node->cond);
    if(!cond_value){
        print_error(99);
        exit(99);
    }

    //Create labels for end and first else if/else part
    int id = new_label();

    char end_label[32];
    snprintf(end_label, sizeof(end_label), "$IFEND%d", id);

    bool has_follow = (node->elseif_list != NULL) || (node->else_b != NULL);

    char else_label[32];
    if(has_follow)
        snprintf(else_label, sizeof(else_label), "$IFELSE%d", id);
    else
        snprintf(else_label, sizeof(else_label), "$IFEND%d", id);


    //Prints jump if eq. Will jump, if the condition resolved in false, wont otherwise
    struct operand jf_ops[3];
    jf_ops[0].type = LABEL;
    jf_ops[0].value = else_label;
    jf_ops[1].type = SYM;
    jf_ops[1].value = cond_value;
    jf_ops[2].type = SYM;
    jf_ops[2].value = "bool@false";

    print_instruction("JUMPIFEQ", 3, jf_ops);

    free(cond_value);

    //Generates if statement code
    if(node->true_b){
        generate_statement(node->true_b);
    }

    //if statement has else/else if statements, prints jump to ensure only this part of the if statement is executed, not any other else/else if part
    if(has_follow){
        struct operand jend[1];
        jend[0].type = LABEL;
        jend[0].value = end_label;
        print_instruction("JUMP", 1, jend);
    }


    //Generates label for the first else if/else statement
    struct operand lbl_else_if[1];
    lbl_else_if[0].type = LABEL;
    lbl_else_if[0].value = else_label;
    print_instruction("LABEL", 1, lbl_else_if);

    //Loops through all the else if statements in the elseif_list
    int else_if_number = 0;
    elseif_node_ext* current_node = node->elseif_list;
    
    while(current_node != NULL){

        //resolve elif condition
        char* elif_cond_value = generate_expression(current_node->cond);
        if(!elif_cond_value){
            print_error(99);
            exit(99);
        }

        //Creates label for the next else if/else
        char next_label[32];
        snprintf(next_label, sizeof(next_label), "$ELSEIF%d_%d", id, else_if_number);
    
        //Same print of the instruction as above
        struct operand elif_ops[3];
        elif_ops[0].type = LABEL;
        elif_ops[0].value = next_label;
        elif_ops[1].type = SYM;
        elif_ops[1].value = elif_cond_value;
        elif_ops[2].type = SYM;
        elif_ops[2].value = "bool@false";


        print_instruction("JUMPIFEQ", 3, elif_ops);

        free(elif_cond_value);

        if(current_node->body != NULL){
            generate_statement(current_node->body);
        }

        if(has_follow){
            struct operand jend[1];
            jend[0].type = LABEL;
            jend[0].value = end_label;
            print_instruction("JUMP", 1, jend);
        }

        struct operand lbl_next[1];
        lbl_next[0].type = LABEL;
        lbl_next[0].value = next_label;
        print_instruction("LABEL", 1, lbl_next);


        current_node = current_node->next;
        else_if_number++;
    }

    //If else statement exists, generates it

    if(node->else_b != NULL){
        generate_statement(node->else_b);
    }
            
    if(has_follow){
        struct operand lend[1];
        lend[0].type = LABEL;
        lend[0].value = end_label;
        print_instruction("LABEL", 1, lend);
    }

    return;
}

static void gen_return(return_node_ext* node){

}

static void gen_var_decl(var_decl_node_ext* node){
    if(node == NULL || node->type->sym_entry == NULL || node->id_node == NULL){
        print_error(99);
        exit(99);
    }

    char* name = node->id_node->sym_entry->name;
    char* prefix;

    switch(node->id_node->sym_entry->item_type){
        case ST_GLOBAL_VAR:
            prefix = "GF@";
            break;
        case ST_LOCAL_VAR:
        case ST_FUNCT_PARAM:
            prefix = "LF@";
            break;
        default:
            prefix = "GF@";
            break;
    }

    size_t len = strlen(prefix) + strlen(name) + 1;
    char* varname = malloc(len);

    if(!varname){
        print_error(99);
        exit(99);
    }

    strcpy(varname, prefix);
    strcat(varname, name);
    
    struct operand op[1];
    op[0].type = VAR;
    op[0].value = varname;

    print_instruction("DEFVAR", 1, op);

    free(varname);
    return;
}

static void gen_block_oneline(block_oneline_node_ext* node){
    if(node == NULL || node->expr == NULL){
        print_error(99);
        exit(99);
    }

    char* result = generate_expression(node->expr);

    if(!result){
        print_error(99);
        exit(99);
    }

    // The result is not assigned anywhere (it's a standalone expr),
    // so we simply free the allocated SYM string.
    free(result);

}

//Expression genereting functions

//Function which takes a binary op node, generates right and left expression, determines correct operation
//based on node token type, converts it to ifjcode instruction and prints it.
//Relust of this is stored in a new temporary variable 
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
static char* gen_bool(bool_node_ext* node){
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

//Function which takes unary op node, checks if its ! and prints it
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

static char* gen_null(null_node_ext* node){
    if(node == NULL){
        print_error(99);
        exit(99);
    }
    char *nil_return = malloc(8);
    if(!nil_return){
        print_error(99);
        exit(99);
    }
    memcpy(nil_return, "nil@nil", 8);
    return nil_return;
}

static char* gen_paren(paren_node_ext* node){
    return generate_expression(node->inner);
}