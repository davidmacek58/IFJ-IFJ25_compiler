/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: print_manager.c
*Autori: xzlucto00 (Tomáš Žluč),
*/

#include <stdio.h>
#include <string.h>
#include "print_manager.h"
#include "instruction_table.h"
#include "generator.h"

/**
 * Function, which prints a instruction with all of its operands 
 * The function first checks, if the provided instruction exists
 * Then it checks if the types of provided operands are correct
 * Function doesn´t explicitly if provided value really matches the declared type (it assumes it does)
 * Then it checks if the number of provided operands is correct
 * Function assumes, it receives the values as prepared strings in desired format
 * 
 * @param instr_name Name of the instruction
 * @param operand_count Number of provided operands
 * @param operands Array of operands
 * 
 * @returns 1 if everything ok, else an aproperiate error code 
*/

int print_instruction(char *instr_name, unsigned operand_count, struct operand operands[]){
    //finds instruction in instruction table
    struct instruction_spec *current_instr = NULL;
    for(int i = 0; i < instruction_table_size; i++){
        if(strcmp(instruction_table[i].name, instr_name) == 0){
            current_instr = &instruction_table[i];
            break;
        }
    }

    //Checks if found, if not, calls "unknown instruction" error
    if(current_instr == NULL){
        return print_error(0);
    }

    //Checks if the correct ammount of operands was passed
    if(current_instr->operand_count != operand_count){
        return print_error(0);
    }

    //Checks if all the operands are the correct type
    for(int i = 0; i < operand_count; i++){
        if(current_instr->operand_types[i] != operands[i].type){
            return print_error(0);
        }
    }

    //if everything ok, prints the instruction on stdout
    fprintf(stdout, "%s", instr_name);
    for(int i = 0; i < operand_count; i++){
        fprintf(stdout, " %s", operands[i].value);
    }
    fprintf(stdout, "\n");

    return 1;
}

/**
 * Function, which prints out an error to the stderr
 * 
 * @param error_code code of an error that ocurred
 * @returns provided error_code
 */

int print_error(int error_code){

    //Based on the error code provided, prints out the aproperiate message to stderr

    fprintf(stderr, "Error %d: internal generator error", 99);
    return error_code;
}