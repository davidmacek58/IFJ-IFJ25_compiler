/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: print_manager.h
*Autori: xzlucto00 (Tomáš Žluč),
*/

#ifndef PRINT_MANAGER_H
#define PRINT_MANAGER_H

#include "instruction_table.h"

int print_instruction(char *instr_name, unsigned operand_count, struct operand operands[]);
int print_error(int error_code);

#endif