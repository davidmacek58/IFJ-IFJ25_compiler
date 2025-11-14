/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: instruction_table.h
*Autori: xzlucto00 (Tomáš Žluč),
*/

#ifndef INSTRUCTION_TABLE_H
#define INSTRUCTION_TABLE_H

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


extern struct instruction_spec instruction_table[];
extern unsigned instruction_table_size;

#endif