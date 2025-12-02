
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: semantic_analyzer.h
*Autori: xkolaca00 (Adam Kolacek),
*/

#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "ast.h"
#include "ast_ext.h"

program_node_ext* run_semantic_analysis(program_node* root);

#endif // SEMANTIC_ANALYZER_H