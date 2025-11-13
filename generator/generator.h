/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: generator.h
*Autori: xzlucto00 (Tomáš Žluč),
*/

#ifndef GENERATOR_H
#define GENERATOR_H

#include "instruction_table.h"
#include "print_manager.h"

//Defines maximum amount of operands an instruction in IFJcode25 can have (3)
#define MAX_OP 3

//List of all the operand types, IFJcode25 supports
enum operand_type{
    VAR,
    SYM,
    LABEL,
    CONST_INT,
    CONST_STRING,
    CONST_BOOL,
    CONST_FLOAT,
    CONST_NIL
};

//struct to keep track of current state
typedef struct {
    int label_counter;
    char *current_frame;
} generator_state_t;


//Structure for one operand, defining type and value
struct operand {
    enum operand_type type;
    char *value;
};

//Structure for an instruction, defining name, number of operands it takes and their types
struct instruction_spec {
    char *name;
    unsigned operand_count;
    enum operand_type operand_types[MAX_OP];
};


void generator_init(void);
void generator_finalize(void);
void generate_program(program_node_ext* root);



#endif // GENERATOR_H