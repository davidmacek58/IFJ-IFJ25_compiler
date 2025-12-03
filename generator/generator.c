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
static void gen_while(while_node_ext* node);
static void gen_var_decl(var_decl_node_ext* node);
static void gen_block_oneline(block_oneline_node_ext* node);
static void gen_class(class_node_ext* node);
static void gen_func(function_node_ext* node);
static void gen_getter(getter_node_ext* node);
static void gen_setter(setter_node_ext* node);
static void gen_expression_statement(expression_statement_node_ext* node);
static void gen_block(block_node_ext* node);

static char* gen_number(number_node_ext* node);
static char* gen_unary_op(unary_op_node_ext* node);
static char* gen_binary_op(binary_op_node_ext* node);
static char* gen_local_id(local_id_node_ext* node);
static char* gen_global_id(global_id_node_ext* node);
static char* gen_bool(bool_node_ext* node);
static char* gen_null(null_node_ext* node);
static char* gen_func_call(function_call_node_ext* node);
static char* gen_string(string_node_ext* node);
static char* gen_ifj_call(ifj_call_node_ext* node);
static char* gen_paren(paren_node_ext* node);


/*
* ======================
* 0. helper functions
* ======================
*/

//Keeps track of number of generated labels
static int label_counter = 0;
static int new_label(){
    return label_counter++;
}

//Keeps track of declared and generated temporary variables
static int tmp_counter = 0;
static int declared_tmps = 0;

//Function for creating new temporary value
static char* new_tmp() {
    //Increments tmp counter, creates buffer for the value and fills it with the temporary var syntax and its index
    int idx = tmp_counter++;
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "LF@%%tmp%d", idx);

    // allocate space for the returned string and copies the content of buffer to it
    char *out = malloc(strlen(buffer) + 1);
    if (!out) {
        print_error();
    }
    strcpy(out, buffer);

    // If index not yet declared, emmits defvar and updates declared tmps
    if (idx >= declared_tmps) {
        struct operand op[1] = {{VAR, out}};
        print_instruction("DEFVAR", 1, op);
        declared_tmps = idx + 1;
    }

    return out;
}

//Counts and returns all the temporary variables needed in any expression
static int count_tmps_in_expression(ast_node_ext* exp) {
    if (!exp){
        return 0;
    }

    switch (exp->type) {
        case EXP_NUMBER_EXT:
        case EXP_BOOL_EXT:
        case EXP_NULL_EXT:
        case EXP_LOCAL_ID_EXT:
        case EXP_GLOBAL_ID_EXT:
        case EXP_STRING_EXT:
            // None of these instructions need any temp vars
            return 0;

        case EXP_UNARY_OP_EXT:
            // unary op needs exactly one temp
            return 1 + count_tmps_in_expression(((unary_op_node_ext*)exp)->operand);

        case EXP_BINARY_OP_EXT:
            //binary op needs exactly two temps
            return 2 +
                count_tmps_in_expression(((binary_op_node_ext*)exp)->left) +
                count_tmps_in_expression(((binary_op_node_ext*)exp)->right);

        case EXP_PAREN_EXT:
            //function calls itself on the body of paren
            return count_tmps_in_expression(((paren_node_ext*)exp)->inner);

        case EXP_IFJ_CALL_EXT:
            {
                int args = 0;
                ast_argument_node_ext* a = ((ifj_call_node_ext*)exp)->args_head;
                while(a) {
                    args += count_tmps_in_expression(a->exp);
                    a = a->next;
                }
                return 1 + args;
            }

        case EXP_FUNC_CALL_EXT:
            {
                int total = 1;
                ast_argument_node_ext* a = ((function_call_node_ext*)exp)->args_head;
                while(a) {
                    total += count_tmps_in_expression(a->exp);
                    a = a->next;
                }
                return total;
            }

        default:
            return 0;
    }
}

//Counts and returns all the temporary variables needed in any statement
static int count_tmps_in_statement(ast_statement_node_ext* st) {
    if (!st){
        return 0;
    }

    switch(st->type) {
        case STA_ASSIGNMENT_EXT:
            return count_tmps_in_expression(((assignment_node_ext*)st)->expr);

        case STA_IF_EXT:
        {
            if_node_ext* n = (if_node_ext*)st;
            return count_tmps_in_expression(n->cond) + count_tmps_in_statement(n->true_b) + count_tmps_in_statement(n->false_b);
        }

        case STA_WHILE_EXT:
        {
            while_node_ext* n = (while_node_ext*)st;
            return count_tmps_in_expression(n->cond) + count_tmps_in_statement(n->block);
        }

        case STA_EXPRESSION_STATEMENT_EXT:
            return count_tmps_in_expression(((expression_statement_node_ext*)st)->exp);

        case STA_BLOCK_ONELINE_EXT:
            return count_tmps_in_expression(((block_oneline_node_ext*)st)->expr);

        default:
            return 0;
    }
}

//Returns true if the statement (including nested blocks) contains any return.
static bool has_return(ast_statement_node_ext* st){
    while (st) {
        if (st->type == STA_RETURN_EXT){
            return true;
        }

        // IF
        if (st->type == STA_IF_EXT) {
            if_node_ext* n = (if_node_ext*) st;
            if (has_return(n->true_b) || has_return(n->false_b)){
                return true;
            }
        }

        // WHILE
        if (st->type == STA_WHILE_EXT) {
            while_node_ext* n = (while_node_ext*) st;
            if (has_return(n->block)){
                return true;
            }
        }

        // BLOCK
        if (st->type == STA_BLOCK_EXT) {
            block_node_ext* n = (block_node_ext*) st;
            if (has_return(n->statement_list)){
                return true;
            }
        }

        st = st->next;
    }
    return false;
}

static program_node_ext* current_program = NULL;

/*
* ======================
* 1. Initialitation
* ======================
*/

//Prints the headers
void generator_init(){
    struct operand main_label[1] = {{LABEL, "$$main"}};

    fprintf(stdout, ".IFJcode25 \n");
    fprintf(stdout, "# ---- start of generated code ---- \n");
    print_instruction("LABEL", 1, main_label);
    print_instruction("CREATEFRAME", 0, NULL);
    print_instruction("PUSHFRAME", 0, NULL);        

    return;
}

//Prints the footer and resets the current_program
void generator_finalize(){
    fprintf(stdout, "# ---- end of generated code ---- \n");
    current_program = NULL;
    return;
}

//Initializes generator, then loops through the entire ast-ext, generates the final code and then finalizes
void generate_program(program_node_ext* program){
    if(program == NULL || program->start == NULL){
        print_error();
    }

    generator_init();
    current_program = program;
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

//Determines what kind of statement node it got and calls corresponding function
static void generate_statement(ast_statement_node_ext* node){
    switch (node->type){
        case STA_ASSIGNMENT_EXT:
            gen_assignment((assignment_node_ext*) node);
            return;
        case STA_IF_EXT:
            gen_if((if_node_ext*) node);
            return;
        case STA_RETURN_EXT:
            gen_return((return_node_ext*) node);
            return;
        case STA_WHILE_EXT:
            gen_while((while_node_ext*) node);
            return;
        case STA_VAR_EXT:
            gen_var_decl((var_decl_node_ext*) node);
            return;
        case STA_BLOCK_ONELINE_EXT:
            gen_block_oneline((block_oneline_node_ext*) node);
            return;
        case STA_CLASS_EXT:
            gen_class((class_node_ext*) node);
            return;
        case STA_FUNC_EXT:
            gen_func((function_node_ext*) node);
            return;
        case STA_GETTER_EXT:
            gen_getter((getter_node_ext*) node);
            return;
        case STA_SETTER_EXT:
            gen_setter((setter_node_ext*) node);
            return;
        case STA_EXPRESSION_STATEMENT_EXT:
            gen_expression_statement((expression_statement_node_ext*) node);
            return;
        case STA_BLOCK_EXT:
            gen_block((block_node_ext*) node);
            return;
        case STA_PROGRAM_EXT:
            break;
        default:
            return;
    }
    
}

//Determines what kind of expression node it got and calls corresponding function
static char* generate_expression(ast_node_ext* exp){
    switch(exp->type){
        case EXP_NUMBER_EXT:
            return gen_number((number_node_ext*) exp);
        case EXP_UNARY_OP_EXT:
            return gen_unary_op((unary_op_node_ext*) exp);
        case EXP_BINARY_OP_EXT:
            return gen_binary_op((binary_op_node_ext*) exp);
        case EXP_LOCAL_ID_EXT:
            return gen_local_id((local_id_node_ext*) exp);
        case EXP_GLOBAL_ID_EXT:
            return gen_global_id((global_id_node_ext*) exp);
        case EXP_BOOL_EXT:
            return gen_bool((bool_node_ext*) exp);
        case EXP_NULL_EXT:
            return gen_null((null_node_ext*) exp);
        case EXP_FUNC_CALL_EXT:
            return gen_func_call((function_call_node_ext*) exp);
        case EXP_STRING_EXT:
            return gen_string((string_node_ext*) exp);
        case EXP_IFJ_CALL_EXT:
            return gen_ifj_call((ifj_call_node_ext*) exp);
        case EXP_PAREN_EXT:
            return gen_paren((paren_node_ext*) exp);
        case EXP_TYPE_EXT:
            print_error();

        default:
            return NULL;
    }
}

/*
* ======================
* 3. Emiter
* ======================
* Note - any space allocated in gen_expression fuctions needs to be freed 
* by its caller - a gen_statement or another gen_expression function
*/

//STATEMENT GENERATING FUNCTION

//Generates IFJcode25 instructions for an assignment (id = expr)
static void gen_assignment(assignment_node_ext* node){
    if(node == NULL || node->id_node == NULL){
        print_error();
    }

    //generates left and right and checks if ok
    char* left_side = gen_local_id(node->id_node);
    char* right_side = generate_expression(node->expr);
    if(!left_side || !right_side) {
        free(left_side);
        free(right_side);   
        print_error();
    }

    struct operand ops[2] = {
        {VAR, left_side},
        {SYM, right_side}
    };

    print_instruction("MOVE", 2, ops);

    free(left_side);
    free(right_side);

    return;
}

//Generates IFJcode25 instructions for an if-statement, including condition evaluation, branching, and optional else-block.
static void gen_if(if_node_ext* node){
    if(node == NULL || node->cond == NULL){
        print_error();
    }

    //resolve condition
    char* cond_value = generate_expression(node->cond);
    if(!cond_value){
        print_error();
    }

    //Create labels for else case if exists, and end
    int id = new_label();

    char else_label[32];
    char end_label[32];

    snprintf(else_label, sizeof(else_label), "$ELSEIF%d", id);
    snprintf(end_label, sizeof(end_label), "$IFEND%d", id);

    //Prints jump if eq. Will jump, if the condition resolved in false, wont otherwise
    struct operand jump_ops[3] = {
        {LABEL, else_label},
        {SYM, cond_value},
        {SYM, "bool@false"}
    };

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

    struct operand lbl_else[1] = {{LABEL, else_label}};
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

///Generates code for a return statement, including evaluating the returned expression and handling frame cleanup
static void gen_return(return_node_ext* node){
    if(node == NULL){
        print_error();
    }

    //Evaluation of the expression
    char* val = NULL;
    if(node->exp != NULL){
        val = generate_expression(node->exp);
        if(!val){
            print_error();
        }
    }

    //Determining, whether to push nil@nil or if there is a return value to be pushed
    struct operand push_op[1];
    if(val == NULL){
        push_op[0].type = SYM;
        push_op[0].value = "nil@nil";
        print_instruction("PUSHS", 1, push_op);
    } else {
        push_op[0].type = SYM;
        push_op[0].value = val;
        print_instruction("PUSHS", 1, push_op);
        free(val);
    }

    //Clean local frame and 
    print_instruction("POPFRAME", 0, NULL);
    print_instruction("RETURN", 0, NULL);
}

//Generates code for a while loop, including predefinition of all the temporary variables, condition evaluation, loop labels, and body execution
static void gen_while(while_node_ext* node){
    if(!node || !node->cond) { 
        print_error(); 
    }
    //Stores the initial tmp vars count, counts all the tmp vars needed, predeclares them and finally updates tmp counter
    int start_tmp = tmp_counter;
    int need = count_tmps_in_expression(node->cond) + count_tmps_in_statement(node->block);
    int target = start_tmp + need;
    while (declared_tmps < target) {
        char buf[32];
        snprintf(buf, sizeof(buf), "LF@%%tmp%d", declared_tmps);

        struct operand op[1] = {{VAR, buf}};
        print_instruction("DEFVAR", 1, op);
        declared_tmps++;
    }

    tmp_counter = start_tmp;

    //prepares start and end labels, then prints the start one
    int id = new_label();
    char start_label[32];
    char end_label[32];

    snprintf(start_label, sizeof(start_label), "$WHILE_START%d", id);
    snprintf(end_label, sizeof(end_label), "$WHILE_END%d", id);

    struct operand op_start[1] = {{LABEL, start_label}};
    print_instruction("LABEL", 1, op_start);

    //Expression evaluation
    char* cond = generate_expression(node->cond);

    struct operand jump_op[3] = {
        {LABEL, end_label},
        {SYM, cond},
        {SYM, "bool@false"}
    };

    print_instruction("JUMPIFEQ", 3, jump_op);
    free(cond);

    //emmits the loop body, then JUMP instruction and finally the end label
    if(node->block){
        generate_statement(node->block);
    }
    
    struct operand back[1] = {{LABEL, start_label}};
    print_instruction("JUMP", 1, back);

    struct operand op_end[1] = {{LABEL, end_label}};
    print_instruction("LABEL", 1, op_end);
}

// Generates code for a variable declaration and emits a DEFVAR for it
static void gen_var_decl(var_decl_node_ext* node){
    if(node == NULL || node->type->sym_entry == NULL || node->id_node == NULL || node->type == NULL){
        print_error();
    }

    //Setting the var name and selecting correct prefix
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

    //Allocating space for the var name, then connecting the prefix and name
    size_t len = strlen(prefix) + strlen(name) + 1;
    char* varname = malloc(len);

    if(!varname){
        print_error();
    }

    strcpy(varname, prefix);
    strcat(varname, name);
    
    //emmiting DEFVAR and freeing allocated space for var names
    struct operand op[1] = {{VAR, varname}};
    print_instruction("DEFVAR", 1, op);

    free(varname);
    return;
}

//Generates code for a block containing exactly one expression
static void gen_block_oneline(block_oneline_node_ext* node){
    if(node == NULL || node->expr == NULL){
        print_error();
    }

    char* result = generate_expression(node->expr);

    if(!result){
        print_error();
    }

    // The result is not assigned anywhere (it's a standalone expr), so we simply free the allocated SYM string
    free(result);
    return;
}

//Generates code for a class body 
static void gen_class(class_node_ext* node) {
    if (node == NULL) {
        print_error();
    }

    block_node_ext* blk = (block_node_ext*) node->block;

    if (blk && blk->base.type == STA_BLOCK_EXT) {
        ast_statement_node_ext* st = blk->statement_list;
        while (st != NULL) {
            generate_statement(st);
            st = st->next;
        }
    }

    return;
}

//Generates code for a function definition, including labels, body, and implicit return handling
static void gen_func(function_node_ext* node){
    if(node == NULL){
        print_error();
    }

    //Determines function name, then creates the end function label and prints jump instruction to this label
    //This is done, because when we first declare the function, we don´t want to execute it right away
    const char* fname = NULL;
    if(node->sym_entry && node->sym_entry->name){
        fname = node->sym_entry->name;
    }
    else if(node->name_token.rt && node->name_token.rt->str){
        fname = node->name_token.rt->str;
    }
    else {
        print_error();
    }

    //Special case for main function, we don´t want to generate any labels or perform any jumps.
    if(strcmp(fname, "main") == 0){
        //Generates body of the function
        ast_statement_node_ext* cur = node->block;
        while(cur){
            generate_statement(cur);
            cur = cur->next;
        }
        return;
    }
    
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "$END_%s", fname);

    char* f_end_name = buffer;
    struct operand jump_op[1] = {{LABEL, f_end_name}};
    print_instruction("JUMP", 1, jump_op);


    //Generates the function name label, used for calling it
    char flabel[256];
    snprintf(flabel, sizeof(flabel), "$%s", fname);
    struct operand lop[1] = { {LABEL, flabel} };
    print_instruction("LABEL", 1, lop);

    //Generates body of the function
    ast_statement_node_ext* cur = node->block;
    while(cur){
        generate_statement(cur);
        cur = cur->next;
    }

    //If function doesn´t have any return value, we have to push implicit nil@nil, because if we didn´t
    //We would try to pop value from empty data stack or we would pop an incorrect one
    if(!has_return(node->block)) {
        struct operand push_nil[1];
        push_nil[0].type = SYM;
        push_nil[0].value = "nil@nil";
        print_instruction("PUSHS", 1, push_nil);

        print_instruction("POPFRAME", 0, NULL);
        print_instruction("RETURN", 0, NULL);
    }

    print_instruction("LABEL", 1, jump_op);
}

//Generates code for a getter method and its implicit return if needed
static void gen_getter(getter_node_ext* node) {
    if (node == NULL) {
        print_error();
    }
      
    //The internal logic works pretty much the same as the gen_func
    const char* gname = NULL;

    if (node->sym_entry && node->sym_entry->name) {
        gname = node->sym_entry->name;
    } else if (node->name_token.rt && node->name_token.rt->str) {
        gname = node->name_token.rt->str;
    } else {
        print_error();
    }

    char buffer[128];
    snprintf(buffer, sizeof(buffer), "$END_%s", gname);

    char* f_end_name = buffer;
    struct operand jump_op[1] = {{LABEL, f_end_name}};
    print_instruction("JUMP", 1, jump_op);

    char label_name[128];
    snprintf(label_name, sizeof(label_name), "$%s", gname);

    struct operand op[1] = {{LABEL, label_name}};
    print_instruction("LABEL", 1, op);

    //Generates the getter body
    ast_statement_node_ext* st = node->block;
    while (st != NULL) {
        generate_statement(st);
        st = st->next;
    }

    // Same as function, implicit nil@nil return
    if (!has_return(node->block)) {
        struct operand push_nil[1] = {{SYM, "nil@nil"}};
        print_instruction("PUSHS", 1, push_nil);
        print_instruction("RETURN", 0, NULL);
    }
    
    print_instruction("LABEL", 1, jump_op);
}

//Generates code for a setter method and its implicit return if needed
static void gen_setter(setter_node_ext* node) {
    if (node == NULL) {
        print_error();
    }

    //The internal logic works pretty much the same as the gen_func and gen_getter
    const char* sname = NULL;

    if (node->sym_entry && node->sym_entry->name) {
            sname = node->sym_entry->name;
    } else if (node->name_token.rt && node->name_token.rt->str) {
        sname = node->name_token.rt->str;
    } else {
        print_error();
    }
    
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "$END_%s", sname);

    char* f_end_name = buffer;
    struct operand jump_op[1] = {{LABEL, f_end_name}};
    print_instruction("JUMP", 1, jump_op);

    char label_name[128];
    snprintf(label_name, sizeof(label_name), "$%s", sname);

    struct operand op[1] = {{LABEL, label_name}};
    print_instruction("LABEL", 1, op);

    if (node->param && node->param->id && node->param->id->sym_entry) {
        const char* pname = node->param->id->sym_entry->name;
        char lf[128];
        snprintf(lf, sizeof(lf), "LF@%s", pname);

        struct operand dop[1] = {{VAR, lf}};
        print_instruction("DEFVAR", 1, dop);
    }

    // body of the setter
    ast_statement_node_ext* st = node->block;
    while (st != NULL) {
        generate_statement(st);
        st = st->next;
    }

    //Implicit nil@nil return
    if (!has_return(node->block)) {
        struct operand push_nil[1] = {{SYM, "nil@nil"}};
        print_instruction("PUSHS", 1, push_nil);
        print_instruction("RETURN", 0, NULL);
    }

    print_instruction("LABEL", 1, jump_op);
    return;
}

//Generates a standalone expression, stores it into temporary var, then frees it
static void gen_expression_statement(expression_statement_node_ext* node){
    if(node == NULL || node->exp == NULL){
        print_error();
    }

    char* tmp = generate_expression(node->exp);
    if(tmp){
        free(tmp); 
    }

}

//Iteratively generates the body of block, similar to main generate_program function
static void gen_block(block_node_ext* node){
    if (!node) {
        print_error();
    }

    ast_statement_node_ext* st = node->statement_list;

    while (st != NULL) {
        generate_statement(st);
        st = st->next;
    }
    return;
}

//Expression genereting functions

//Function which takes a number node and generates int@/float@ expression, ready for ifjcode output
static char* gen_number(number_node_ext* node){
    if(node == NULL){
        return NULL;
    }

    double value = node->value;
    double intpart;

    char buffer[64];

    //Decides if the value is int or float
    if(modf(value, &intpart) == 0.0){
        long long int_value = (long long) intpart;
        sprintf(buffer, "int@%lld", int_value);
    }
    else{
        sprintf(buffer, "float@%g", value);
    }

    char* output = malloc(strlen(buffer) + 1);
    if(!output){
        return NULL;
    }

    strcpy(output, buffer);
    return output;
}

//Function which takes unary op node, checks if its ! and prints it
static char* gen_unary_op(unary_op_node_ext* node){
    if(node == NULL){
        return NULL;
    }

    char *operand = generate_expression(node->operand);

    if(operand == NULL){
        print_error();
    }

    if(node->token.type != TT_NOT){
        free(operand);
        print_error();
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

/*  Function which takes a binary op node, generates right and left expression, determines correct operation
    based on node token type, converts it to ifjcode instruction and prints it.
    Result of this is stored in a new temporary variable */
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
        print_error();
    }

    //Selects correct instuction based on token
    char* instruction = NULL;
    bool negate = false;

    char* op_type = new_tmp();
    char* tmp = new_tmp();

    
    struct operand instr_ops[3] = {
        {VAR, tmp},
        {SYM, left_side},
        {SYM, right_side}
    };

    switch(node->token.type){
        case TT_PLUS:{
            //In case of a PLUS operand, necesarry to print instruction to resolve type of the variables
            //Then a branch for the case it´s string and a branch in case it´s a number, also generates the jump expressions to detrmine, which one to execute
            struct operand plus_type_ops[2] = {
                {VAR, op_type},
                {SYM, left_side}
            };            

            //Instruction to determine type
            print_instruction("TYPE", 2, plus_type_ops);


            //Create label for CONCAT branch and for BINARYEND 
            int plus_id = new_label();
            char concat_label[32];
            char plus_end[32];
            snprintf(concat_label, sizeof(concat_label), "$CONCAT%d", plus_id);
            snprintf(plus_end, sizeof(plus_end), "$BINARYEND%d", plus_id);

            //Emmits jump instruction, if the previous type is string@string
            struct operand plus_comp_ops[3] = {
                {LABEL, concat_label},
                {SYM, op_type},
                {SYM, "string@string"}
            };
            print_instruction("JUMPIFEQ", 3, plus_comp_ops);

            //Prints ADD instruction and a jump instruction to the end 
            print_instruction("ADD", 3, instr_ops);
            struct operand plus_jump_op[1] = {{LABEL, plus_end}};
            print_instruction("JUMP", 1, plus_jump_op);
            
            //Prints the concat label and CONCAT isntruction
            struct operand concat_label_op[1] = {{LABEL, concat_label}};
            print_instruction("LABEL", 1, concat_label_op);
            print_instruction("CONCAT", 3, instr_ops);

            //Prints the END label
            struct operand plus_end_label_op[1] = {{LABEL, plus_end}};
            print_instruction("LABEL", 1, plus_end_label_op);

            //Frees all necesarry allocated memory and returns tmp
            free(op_type);
            free(left_side);
            free(right_side);

            return tmp;
        }
        case TT_MINUS:
            instruction = "SUB";
            break;
        case TT_MUL:
            instruction = "MUL";
            break;
        case TT_DIV:{
            //Same problem asi with PLUS, just between ints or floats (IDIV, DIV)
            struct operand div_type_ops[2] = {
                {VAR, op_type},
                {SYM, left_side}
            };

            //Prints instruction to determine if number is int or not
            print_instruction("ISINT", 2, div_type_ops);

            //Creates labels for IDIV and binary end
            int div_id = new_label();
            char idiv_label[32];
            char div_end[32];
            snprintf(idiv_label, sizeof(idiv_label), "$IDIV%d", div_id);
            snprintf(div_end, sizeof(div_end), "$BINARYEND%d", div_id);

            //Emmits jump instruction, if the previous type is bool@true
            struct operand div_comp_ops[3] = {
                {LABEL, idiv_label},
                {SYM, op_type},
                {SYM, "bool@true"}
            };
            print_instruction("JUMPIFEQ", 3, div_comp_ops);

            //Prints DIV instruction and a jump instruction to the end 
            struct operand div_jump_op[1] = {{LABEL, div_end}};
            print_instruction("DIV", 3, instr_ops);
            print_instruction("JUMP", 1, div_jump_op);
            
            //Prints IDIV label and instruction 
            struct operand idiv_label_op[1] = {{LABEL, idiv_label}};
            print_instruction("LABEL", 1, idiv_label_op);
            print_instruction("IDIV", 3, instr_ops);
       
            //Prints END label
            struct operand div_end_label_op[1] = {{LABEL, div_end}};
            print_instruction("LABEL", 1, div_end_label_op);

            //Frees all necesarry allocated memory and returns tmp
            free(op_type);
            free(left_side);
            free(right_side);

            return tmp;
        }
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
        print_error();
    }

    struct operand op[3] = {
        {VAR, tmp},
        {SYM, left_side},
        {SYM, right_side}
    };
    
    print_instruction(instruction, 3, op);

    if(negate == true){
        struct operand negop[2] = {
            {VAR, tmp},
            {SYM, tmp}
        };
        print_instruction("NOT", 2, negop);
    }

    free(left_side);
    free(right_side);

    return tmp;
}

//Function which takes local id node and generates local id expression, ready for ifjcode output
static char* gen_local_id(local_id_node_ext* node){
    if(node == NULL || node->sym_entry == NULL || node->sym_entry->name == NULL){
        char *nil_return = malloc(8);
        if (!nil_return){
            return NULL;
        }
        memcpy(nil_return, "nil@nil", 8);
        return nil_return;
    }

    //Finds the name and prepares the prefix, then combines them into one string and returns it
    const char* name = node->sym_entry->name;
    const char* prefix = "LF@";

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

//Works the exact same as gen_local_id, but instead of LF@ prefix, uses GF@
static char* gen_global_id(global_id_node_ext* node){
    if(node == NULL || node->sym_entry == NULL || node->sym_entry->name == NULL){
        char *nil_return = malloc(8);
        if(!nil_return){
            print_error();
        }
        memcpy(nil_return, "nil@nil", 8);
        return nil_return;
    }
    
    const char* prefix = "GF@";
    const char* name = node->sym_entry->name;

    size_t prefix_len = strlen(prefix);
    size_t name_len = strlen(name);

    char* out = malloc(name_len + prefix_len + 1);
    if(!out){
        print_error();
    }

    memcpy(out, prefix, prefix_len);
    memcpy(out + prefix_len, name, name_len);
    out[prefix_len + name_len] = '\0';

    return out;
}

//Function which takes bool literal node and generates bool@true/false, ready for ifjcode output
static char* gen_bool(bool_node_ext* node){
    if(node == NULL){
        return NULL;
    }

    //Takes value from node, if true, returns 'bool@true' string, if false, return 'bool@false' instead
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

//Function, which generates the nil@nil expression, which is IFJcode equivalent of NULL
static char* gen_null(null_node_ext* node){
    if(node == NULL){
        print_error();
    }
    char *nil_return = malloc(8);
    if(!nil_return){
        print_error();
    }
    memcpy(nil_return, "nil@nil", 8);
    return nil_return;
}

// Function which generates IFJcode instructions to call a function
static char* gen_func_call(function_call_node_ext* node){
    if(node == NULL || node->id_node == NULL || node->id_node->sym_entry == NULL){
        print_error();
    }

    //Gets the function name from node
    const char* func_name = node->id_node->sym_entry->name;
    if(!func_name){
        print_error();
    }

    //Finds the function definition and it´s parameters
    function_node_ext* func_def = NULL;
    if(current_program != NULL){
        ast_statement_node_ext* cur = current_program->start;
        while(cur != NULL){
            if(cur->type == STA_FUNC_EXT){
                function_node_ext* f = (function_node_ext*) cur;
                if(f->sym_entry && f->sym_entry->name && strcmp(f->sym_entry->name, func_name) == 0){
                    func_def = f;
                    break;
                }
            }
            cur = cur->next;
        }
    }

    //Prints instruction to prepare a new frame
    print_instruction("CREATEFRAME", 0, NULL);

    //For each argument for the function a tf variable is created and a value is set to it
    ast_argument_node_ext* arg = node->args_head;
    int arg_index = 0;
    while(arg != NULL){
        //Argument evaluation
        char* arg_value = generate_expression(arg->exp);
        if(!arg_value){
            print_error();
        }

        //Finds the paramete name
        const char* pname = NULL;
        if(func_def != NULL){
            ast_param_node_ext* p = func_def->params;
            int i = 0;
            while(p != NULL && i < arg_index){
                p = p->next; i++;
            }
            if(p != NULL && p->id && p->id->sym_entry && p->id->sym_entry->name){
                pname = p->id->sym_entry->name;
            }
        }

        //Prepares the variable name in TF, if no name is available, fallback to index
        char *tfname = NULL;
        if(pname){
            size_t tf_len = strlen("TF@") + strlen(pname) + 1;
            tfname = malloc(tf_len);
            if(!tfname){ free(arg_value); print_error();}
            snprintf(tfname, tf_len, "TF@%s", pname);
        } else {
            char buf[32];
            snprintf(buf, sizeof(buf), "TF@%%arg%d", arg_index);
            tfname = malloc(strlen(buf) + 1);
            if(!tfname){ free(arg_value); print_error();}
            strcpy(tfname, buf);
        }

        // DEFVAR TF@...
        struct operand defop[1] = {{VAR, tfname}};
        print_instruction("DEFVAR", 1, defop);

        // Moves value to TF@
        struct operand mv[2] = {
            {VAR, tfname},
            {SYM, arg_value}
        };
        print_instruction("MOVE", 2, mv);

        free(tfname);
        free(arg_value);

        arg = arg->next;
        arg_index++;
    }

    //Generate instruction, which pushes frame (generated TF are now available as LF variables)
    print_instruction("PUSHFRAME", 0, NULL);

    //Calls the function
    char labelbuf[256];
    snprintf(labelbuf, sizeof(labelbuf), "$%s", func_name);
    struct operand callop[1] = {{LABEL, labelbuf}};
    print_instruction("CALL", 1, callop);

    //Pops retur value
    char* ret = new_tmp();
    struct operand popsop[1] = {{VAR, ret}};
    print_instruction("POPS", 1, popsop);

    return ret;
}

//Function which goes through the provided string and replaces any non printable character to its ascii value in the \XYZ decimal format and ads string@ prefix
//Example "Hello world" -> "Hello\032world"
static char* gen_string(string_node_ext* node){
    if(node == NULL || node->str == NULL){
        char *nil_return = malloc(8);
        if (!nil_return){
            return NULL;
        }
        memcpy(nil_return, "nil@nil", 8);
        return nil_return;
    }

    //Gets the string from node
    const char* in = node->str;
    size_t in_len = strlen(in);

    //Loops through the entire string for the first time and checks each characters to determine length needed for the final string
    //If it´sprintable, increments string_len counter by 1, if not, increment it by 4
    unsigned upper_printable_bound = 126;
    unsigned lower_printable_bound = 32;

    size_t string_len = 0;
    for(size_t i = 0; i < in_len; i++){
        unsigned char c = (unsigned char) in[i];

        if(c >= lower_printable_bound && c <=upper_printable_bound && c != '"' && c != '\\'){
            string_len++;
        }else{
            string_len +=4;
        }
    }

    //Creates prefix and allocates memory for the combined final string and prefix
    const char* prefix = "string@";

    size_t prefix_len = strlen(prefix);
    size_t total_len = prefix_len + string_len + 1;

    char* out = malloc(total_len);
    if(!out){
        print_error();
    }

    char *p = out;
    memcpy(p, prefix, prefix_len);
    p+= prefix_len;

    //Loops through the entire string for the first time and replaces each nonprintable character,
    //with a \ followed by its decimal ascii value, then returns the final string
    for(size_t i = 0; i < in_len; i++){
        unsigned char c = (unsigned char)in[i];
        if(c >= lower_printable_bound && c <= upper_printable_bound && c != '"' && c != '\\'){
            *p++ = (char) c;
        }else{
            int written = snprintf(p, 5, "\\%03u", (unsigned)c);
            if(written != 4){
                free(out);
                print_error();
            }
            p+= 4;
        }
    }

    *p = '\0';

    return out;
}

//Function for generating instructions which represent built in functions 
static char* gen_ifj_call(ifj_call_node_ext* node){
    if(node == NULL || node->func_name_token.rt == NULL || node->func_name_token.rt->str == NULL){
        print_error();
    }

    const char* rawname = node->func_name_token.rt->str;

    //Case for tolerating both write and Ifj.write notation
    const char* name = rawname;
    if(strncmp(rawname, "Ifj.", 4) == 0){
        name = rawname + 4;
    }

    // Helper: count args
    int argc = 0;
    ast_argument_node_ext* a = node->args_head;
    while(a){
        argc++;
        a = a->next;
    }

// Write with one argument
    if(strcmp(name, "write") == 0){
        if(argc != 1){
            print_error();
        }

        // evaluate argument
        ast_argument_node_ext* arg = node->args_head;
        char* val = generate_expression(arg->exp);
        if(!val){
            print_error();
        }

        // WRITE value
        struct operand wop[1] = {{SYM, val}};
        print_instruction("WRITE", 1, wop);

        free(val);

        // Automatic newLine - necesarry
        struct operand nl[1] = {{SYM, "string@\\010"}};
        print_instruction("WRITE", 1, nl);

        // write returns no real value
        char* tmp = new_tmp();
        struct operand mv[2] = {
            {VAR, tmp},
            {SYM, "nil@nil"}
        };
        print_instruction("MOVE", 2, mv);

        return tmp;
    }

    //Read int
    if(strcmp(name, "readInt") == 0 || strcmp(name, "inputi") == 0 || strcmp(name, "readNum") == 0){
        if(argc != 0){
            print_error();
        }
        char* tmp = new_tmp();
        struct operand rop[2] = {
            {VAR, tmp},
            {SYM, "int"}
        };
        print_instruction("READ", 2, rop);
        return tmp;
    }

    //Read double
    if(strcmp(name, "readDouble") == 0 || strcmp(name, "inputf") == 0){
        if(argc != 0){
            print_error();
        }
        char* tmp = new_tmp();
        struct operand rop[2] = {
            {VAR, tmp},
            {SYM, "float"}
        };
        print_instruction("READ", 2, rop);
        return tmp;
    }

    //Read string
    if(strcmp(name, "readString") == 0 || strcmp(name, "inputs") == 0){
        if(argc != 0){
            print_error();
        }
        char* tmp = new_tmp();
        struct operand rop[2] = {
            {VAR, tmp},
            {SYM, "string"}
        };
        print_instruction("READ", 2, rop);
        return tmp;
    }

    //Read bool
    if(strcmp(name, "readBool") == 0){
        if(argc != 0){
            print_error();
        }
        char* tmp = new_tmp();
        struct operand rop[2] = {
            {VAR, tmp},
            {SYM, "bool"}
        };
        print_instruction("READ", 2, rop);
        return tmp;
    }

    else{
        print_error();
    }
    
    return NULL;
}

//Parentheses have no syntax in IFJcode, so this function simply generates the inner expression
static char* gen_paren(paren_node_ext* node){
    return generate_expression(node->inner);
}