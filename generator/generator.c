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

static void gen_assignment(expression_statement_node_ext* node);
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

static program_node_ext* current_program = NULL;

/*
* ======================
* 1. Initialitation
* ======================
*/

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

    current_program = program;

    generator_init();

    ast_statement_node_ext* current_statement = program->start;

    while(current_statement != NULL){
        generate_statement(current_statement);
        current_statement = current_statement->next;
    }

    generator_finalize();
    current_program = NULL;
    
    return;
}

/*
* ======================
* 2. Dispatcher
* ======================
*/

static void generate_statement(ast_statement_node_ext* node){

    switch (node->type){
        case STA_ASSIGNMENT_EXT:
            gen_assignment((expression_statement_node_ext*) node);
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
    char* right_side = generate_expression(node->expr);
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

static void gen_class(class_node_ext* node){

}

static void gen_func(function_call_node_ext* node){

}

static void gen_getter(getter_node_ext* node){

}

static void gen_setter(setter_node_ext* node){

}

static void gen_expression_statement(expression_statement_node_ext* node){

}

static void gen_block(block_node_ext* node){

}

//Expression genereting functions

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
        int alloc_space = snprintf(NULL, 0, "int@%lld", int_value);
        //snprintf returns the string length without the "\0" character
        //space for character needs to be added manually
        char* output = malloc((size_t) alloc_space + 1);

        if(!output){
            return NULL;
        }

        snprintf(output, (size_t)alloc_space+1, "int@%lld", int_value);
        return output;
    }
    else{

        int alloc_space = snprintf(NULL, 0, "float@%a", value);
        char* output = malloc((size_t)alloc_space + 1);

        if(!output){
            return NULL;
        }

        snprintf(output, (size_t)alloc_space+1, "float@%a", value);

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
            char* op_type = new_tmp();
            char* plus_tmp = new_tmp();

            struct operand type_ops[2] = {
                {VAR, op_type},
                {SYM, left_side}
            };

            print_instruction("TYPE", 2, type_ops);

            int id = new_label();

            char concat_label[32];
            char plus_end[32];

            snprintf(concat_label, sizeof(concat_label), "$CONCAT%d", id);
            snprintf(plus_end, sizeof(plus_end), "$BINARYEND%d", id);

            struct operand comp_ops[3] = {
                {LABEL, concat_label},
                {SYM, op_type},
                {SYM, "string@string"}
            };

            print_instruction("JUMPIFEQ", 3, comp_ops);

            struct operand instr_ops[3] = {
                {VAR, plus_tmp},
                {SYM, left_side},
                {SYM, right_side}
            };

            print_instruction("ADD", 3, instr_ops);

            struct operand jump_op[1] = {LABEL, plus_end};

            print_instruction("JUMP", 1, jump_op);
            
            struct operand concat_label_op[1] = {LABEL, concat_label};
            
            print_instruction("LABEL", 1, concat_label_op);
            print_instruction("CONCAT", 3, instr_ops);

            //6) vytisknout end            

            struct operand end_label_op[1] = {LABEL, plus_end};
            print_instruction("LABEL", 1, end_label_op);

            free(op_type);
            free(left_side);
            free(right_side);

            return plus_tmp;

        case TT_MINUS:
            instruction = "SUB";
            break;
        case TT_MUL:
            instruction = "MUL";
            break;
        case TT_DIV:
            char* div_tmp = new_tmp();
            char* op_type = new_tmp();

            struct operand type_ops[2] = {
                {VAR, op_type},
                {SYM, left_side}
            };

            print_instruction("TYPE", 2, type_ops);

            int id = new_label();

            char idiv_label[32];
            char div_end[32];

            snprintf(idiv_label, sizeof(idiv_label), "$IDIV%d", id);
            snprintf(div_end, sizeof(div_end), "$BINARYEND%d", id);

            struct operand comp_ops[3] = {
                {LABEL, idiv_label},
                {SYM, op_type},
                {SYM, "string@int"}
            };

            print_instruction("JUMPIFEQ", 3, comp_ops);

            struct operand instr_ops[3] = {
                {VAR, div_tmp},
                {SYM, left_side},
                {SYM, right_side}
            };

            struct operand jump_op[1] = {LABEL, div_end};

            print_instruction("DIV", 3, instr_ops);
            print_instruction("JUMP", 1, jump_op);
            
            struct operand idiv_label_op[1] = {LABEL, idiv_label};
            print_instruction("LABEL", 1, idiv_label_op);
            print_instruction("IDIV", 3, instr_ops);
       

            struct operand end_label_op[1] = {LABEL, div_end};
            print_instruction("LABEL", 1, end_label_op);

            free(op_type);
            free(left_side);
            free(right_side);


            return div_tmp;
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

static char* gen_global_id(global_id_node_ext* node){
    if(node == NULL || node->sym_entry == NULL || node->sym_entry->name == NULL){
        char *nil_return = malloc(8);
        if(!nil_return){
            print_error(99);
            exit(99);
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
        print_error(99);
        exit(99);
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

static char* gen_func_call(function_call_node_ext* node){
    if(node == NULL || node->id_node == NULL || node->id_node->sym_entry == NULL){
        print_error(99);
        exit(99);
    }

    // function name (from id_node)
    const char* func_name = node->id_node->sym_entry->name;
    if(!func_name){
        print_error(99);
        exit(99);
    }

    // Find function definition node in current_program by name
    if(current_program == NULL){
        // generator not initialized with program
        print_error(99);
        exit(99);
    }

    ast_statement_node_ext* cur = current_program->start;
    function_node_ext* func_def = NULL;
    while(cur != NULL){
        if(cur->type == STA_FUNC_EXT){
            function_node_ext* fnode = (function_node_ext*) cur;
            if(fnode->name_token.type == node->id_node->token.type) {
                // name token types match — but safer to compare sym_entry name
            }
            if(fnode->sym_entry && fnode->sym_entry->name && strcmp(fnode->sym_entry->name, func_name) == 0){
                func_def = fnode;
                break;
            }
        }
        cur = cur->next;
    }

    if(func_def == NULL){
        // function definition not found in AST — cannot know parameter names
        // treat as error (you may choose to fallback to indexed TF@%1 style instead)
        print_error(99);
        exit(99);
    }

    // 1) CREATEFRAME
    print_instruction("CREATEFRAME", 0, NULL);

    // 2) For each argument evaluate expression, find corresponding parameter by index,
    //    DEFVAR TF@<param_name> and MOVE TF@<param_name> <arg_value>
    ast_argument_node_ext* arg = node->args_head;
    int arg_index = 0;
    while(arg != NULL){
        // evaluate argument -> returns allocated SYM string
        char* arg_value = generate_expression(arg->exp);
        if(!arg_value){
            print_error(99);
            exit(99);
        }

        // find corresponding parameter in func_def->params by index
        ast_param_node_ext* p = func_def->params;
        int i = 0;
        while(p != NULL && i < arg_index){
            p = p->next;
            i++;
        }

        if(p == NULL || p->id == NULL || p->id->sym_entry == NULL || p->id->sym_entry->name == NULL){
            // no parameter to match this argument -> error
            free(arg_value);
            print_error(99);
            exit(99);
        }

        const char* pname = p->id->sym_entry->name;

        // build TF@<pname>
        size_t tf_len = strlen("TF@") + strlen(pname) + 1;
        char* tfname = malloc(tf_len);
        if(!tfname){
            free(arg_value);
            print_error(99);
            exit(99);
        }
        snprintf(tfname, tf_len, "TF@%s", pname);

        // DEFVAR TF@pname
        struct operand defop[1];
        defop[0].type = VAR;
        defop[0].value = tfname;
        print_instruction("DEFVAR", 1, defop);

        // MOVE TF@pname arg_value
        struct operand mv[2];
        mv[0].type = VAR;
        mv[0].value = tfname;
        mv[1].type = SYM;
        mv[1].value = arg_value;
        print_instruction("MOVE", 2, mv);

        free(tfname);
        free(arg_value);

        arg = arg->next;
        arg_index++;
    }

    // 3) CALL GF@<func_name>
    char labelbuf[256];
    snprintf(labelbuf, sizeof(labelbuf), "GF@%s", func_name);
    struct operand callop[1];
    callop[0].type = LABEL;
    callop[0].value = labelbuf;
    print_instruction("CALL", 1, callop);

    // 4) POPS into new temp and return it
    char* ret = new_tmp(); // this does DEFVAR LF@%tmpX already

    struct operand popsop[1];
    popsop[0].type = VAR;
    popsop[0].value = ret;
    print_instruction("POPS", 1, popsop);

    return ret;
}

static char* gen_string(string_node_ext* node){
    if(node == NULL || node->str == NULL){
        char *nil_return = malloc(8);
        if (!nil_return){
            return NULL;
        }
        memcpy(nil_return, "nil@nil", 8);
        return nil_return;
    }

    const char* in = node->str;
    size_t in_len = strlen(in);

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

    const char* prefix = "string@";

    size_t prefix_len = strlen(prefix);
    size_t total_len = prefix_len + string_len + 1;

    char* out = malloc(total_len);
    if(!out){
        print_error(99);
        exit(99);
    }

    char *p = out;
    memcpy(p, prefix, prefix_len);
    p+= prefix_len;

    for(size_t i = 0; i < in_len; i++){
        unsigned char c = (unsigned char)in[i];
        if(c >= lower_printable_bound && c <= upper_printable_bound && c != '"' && c != '\\'){
            *p++ = (char) c;
        }else{
            int written = snprintf(p, 5, "\\%03u", (unsigned)c);
            if(written != 4){
                free(out);
                print_error(99);
                exit(99);
            }
            p+= 4;
        }
    }

    *p = '\0';

    return out;
}

static char* gen_paren(paren_node_ext* node){
    return generate_expression(node->inner);
}