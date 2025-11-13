/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: instruction_table.c
*Autori: xzlucto00 (Tomáš Žluč),
*/
#include <stdio.h>
#include "instruction_table.h"
#include "generator.h"

//This file keeps all the instructions of IFJcode25
//The table stores instructions in  structures defined in print_manager.h
//The structures keep track of instruction name, number of operands and their types

struct instruction_spec instruction_table[] = {
    //10.4.1 - Instructions for working with frames and callaing functions
    {"MOVE", 2, {VAR, SYM} },
    {"CREATEFRAME", 0, { 0 }},
    {"PUSHFRAME", 0, { 0 }},
    {"POPFRAME", 0, { 0 }},
    {"DEFVAR", 1, {VAR}},
    {"CALL", 1, {LABEL}},
    {"RETURN", 0, { 0 }},

    //10.4.2 - Instructions for working with data stack
    {"PUSHS", 1, {SYM}},
    {"POPS", 1, {VAR}},
    {"CLEARS", 0, { 0 }},
    
    //10.4.3 - Arithmetic, relation, boolean and conversion instructions
    {"ADD", 3, {VAR, SYM, SYM}},
    {"SUB", 3, {VAR, SYM, SYM}},
    {"MUL", 3, {VAR, SYM, SYM}},
    {"DIV", 3, {VAR, SYM, SYM}},
    {"IDIV", 3, {VAR, SYM, SYM}},

    {"ADDS", 0, { 0 }},
    {"SUBS", 0, { 0 }},
    {"MULS", 0, { 0 }},
    {"DIVS", 0, { 0 }},
    {"IDIVS", 0, { 0 }},

    {"LT", 3, {VAR, SYM, SYM}},
    {"GT", 3, {VAR, SYM, SYM}},
    {"EQ", 3, {VAR, SYM, SYM}},    

    {"LTS", 0, { 0 }},
    {"GTS", 0, { 0 }},
    {"EQS", 0, { 0 }},

    {"AND", 3, {VAR, SYM, SYM}},
    {"OR", 3, {VAR, SYM, SYM}},
    {"NOT", 3, {VAR, SYM, SYM}},
    
    {"ANDS", 0, { 0 }},
    {"ORS", 0, { 0 }},
    {"NOTS", 0, { 0 }},

    {"INT2FLOAT", 2, {VAR, SYM}},
    {"FLOAT2INT", 2, {VAR, SYM}},
    {"INT2CHAR", 2, {VAR, SYM}},
    {"STRI2INT", 3, {VAR, SYM, SYM}},
    {"FLOAT2STR", 2, {VAR, SYM}},
    {"INT2STR", 2, {VAR, SYM}},

    {"INT2FLOATs", 0, { 0 }},
    {"FLOAT2INTs", 0, { 0 }},
    {"INT2CHARs", 0, { 0 }},
    {"STRI2INTs", 0, { 0 }},
    {"FLOAT2STRs", 0, { 0 }},
    {"INT2STRs", 0, { 0 }},

    //10.4.4 - IO instructions
    {"READ", 2, {VAR, SYM}},
    {"WRITE", 1, {SYM}},

    //10.4.5 - String instructions
    {"CONCAT", 3, {VAR, SYM, SYM}},
    {"STRLEN", 2, {VAR, SYM}},
    {"GETCHAR", 3, {VAR, SYM, SYM}},
    {"SETCHAR", 3, {VAR, SYM, SYM}},

    //10.4.6 - Type instructions
    {"TYPE", 2, {VAR, SYM}},
    {"ISINT", 2, {VAR, SYM}},
    {"TYPES", 0, { 0 }},
    {"ISINTS", 0, { 0 }},

    //10.4.7 - Program flow controll instructions
    {"LABEL", 1, {LABEL}},
    {"JUMP", 1, {LABEL}},
    {"JUMPIFEQ", 3, {LABEL, SYM, SYM}},
    {"JUMPIFNEQ", 3, {LABEL, SYM, SYM}},
    {"JUMPIFEQS", 1, {LABEL}},
    {"JUMPIFNEQS", 1, {LABEL}},
    {"EXIT", 1, {SYM}},

    //10.4.8 - Debugging instuctions
    {"BREAK", 0, { 0 }},
    {"DPRINT", 1, {SYM}}
};

unsigned instruction_table_size = sizeof(instruction_table) / sizeof(instruction_table[0]);