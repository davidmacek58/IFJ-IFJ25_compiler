#include <stdio.h>

#include "parser/parser.h"
#include "semantic_analyzer/semantic_analyzer.h"
#include "semantic_analyzer/ast_builder_ext.h"
#include "semantic_analyzer/ast_ext.h"
#include "generator/generator.h"


// Pokud máš i print_ext_ast()
// #include "semantic_analyzer/ast_ext.h"

int main(void) {
    reader* reader;
    parser* parser;
    ast_statement_node* ast_root;

    const char* file_name = "test_code.txt";
    FILE* input_file = fopen(file_name, "r");

    if (input_file == NULL) {
        fprintf(stderr, "Error opening file\n");
        return 1;
    }

    reader = reader_init(input_file);
    if (!reader) {
        fprintf(stderr, "Error init reader\n");
        fclose(input_file);
        return 1;
    }

    parser = parser_init(reader);
    if (!parser) {
        fprintf(stderr, "Error init parser\n");
        fclose(input_file);
        return 1;
    }

    //
    // 1) PARSING → AST
    //
    ast_root = parse(parser);
    if (!ast_root) {
        fprintf(stderr, "PARSER ERROR — parse() returned NULL\n");
        goto cleanup;
    }

    printf("\n==== ORIGINAL AST ====\n");
    print_ast_statement(ast_root, 0);

    //
    // 2) Semantic context
    //
    semantic_context_t ctx;
    init_semantic_context(&ctx);

    //
    // 3) EXT AST BUILDING
    //
    ast_statement_node_ext* ext_root = build_statement_ext(&ctx, ast_root);
    if (!ext_root) {
        printf("\nEXT AST building FAILED\n");
        goto cleanup;
    }
    

    //
    // 4) SEMANTIC ANALYSIS
    //
    semantic_error_t result = semantic_analyze(ast_root, &ext_root);
    if (result != SEM_OK) {
        printf("\nSEMANTIC ERROR: %d\n", result);
    } else {
        printf("\nSEMANTIC ANALYSIS OK\n");
    }

    printf("\n==== EXT AST BUILT ====\n");
    print_ast_statement_ext(ext_root, 0);

    program_node_ext* ext_root_2 = (program_node_ext*)ext_root;

    generate_program(ext_root_2);

cleanup:
    free_ast_statement(ast_root);
    parser_dispose(parser);
    reader_dispose(reader);
    fclose(input_file);

    return 0;
}
