/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: generator.h
*Autori: xzlucto00 (Tomáš Žluč),
*/

#ifndef GENERATOR_H
#define GENERATOR_H

#include "instruction_table.h"
#include "print_manager.h"
#include "../semantic-analyzer/ast_ext.h"
#include "../symtable/symtable.h"


void generator_init(void);
void generator_finalize(void);
void generate_program(program_node_ext* root);



#endif // GENERATOR_H