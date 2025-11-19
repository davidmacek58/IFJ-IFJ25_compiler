/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: main.c
*Autori: xmacekd00 (David Macek), xschorj00 (Jan Schoř),
*/


#include <stdio.h>
#include "parser/parser.h"
#include "semantic_analyzer/semantic_analyzer.h"
#include "semantic_analyzer/ast_builder_ext.h"
#include "semantic_analyzer/ast_ext.h"
#include "generator/generator.h"

int main(void) {
    
    reader* reader;
    parser* parser;
    ast_statement_node* ast_root;

    /*
    const char* file_name = "test_code.txt";
    FILE* input_file = fopen(file_name, "r");

    if (input_file == NULL) {
        fprintf(stderr, "Error opening file");
        return 99;
    }
    */

    reader = reader_init(stdin);
    if (!reader) {
        fprintf(stderr, "Error init reader");
        //fclose(input_file);
        return 99;
    } 

    parser = parser_init(reader);
    if (!parser) {
        fprintf(stderr, "Error init parser");
        //fclose(input_file);
        return 99;
    }

    ast_root = parse(parser);
    if (parser->parser_err_code) {
        int err_code = parser->parser_err_code;
        parser_dispose(parser);
        return err_code;
    }

    //printf("%d\n", parser->parser_err_code); // err code from scanner or parser

    semantic_context_t ctx;
    init_semantic_context(&ctx);

    ast_statement_node_ext* ext_root = build_statement_ext(&ctx, ast_root);

    semantic_error_t result = semantic_analyze(ast_root, &ext_root);
    if (result != SEM_OK) {
        fprintf(stderr, "\nSEMANTIC ERROR: %d\n", result);
        parser_dispose(parser);
        free_ast_statement(ast_root);
        return result;
    }

    program_node_ext* ext_root_2 = (program_node_ext*)ext_root;
    generate_program(ext_root_2);



    free_ast_statement(ast_root);
    parser_dispose(parser);
    reader_dispose(reader);

    //fclose(input_file);

    return 0;
}