/*
 * Project: IFJ25 Compiler
 * File: semantic_analyzer.c
 * Author: xkolaca00 (Adam Kolacek)
 */

#include "semantic_analyzer.h"
#include "semantic_context.h"
#include "builtins.h"
#include "ast_builder_ext.h"
#include "semantic_errors.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h> 

static int count_params(ast_param_node* params) {
    int count = 0;
    while (params != NULL) {
        count++;
        params = params->next;
    }
    return count;
}

program_node_ext* run_semantic_analysis(program_node* root) {
    if (!root) return NULL;

    semantic_context_t ctx; 
    symtable_init(&ctx.global_tab);
    
    // Initialize the frame stack
    if (!scope_stack_init(&ctx.local_stack)) {
        fprintf(stderr, "Internal error: Stack initialization failed.\n");
        exit(SEM_INTERNAL_ERROR);
    }
    
    ctx.inside_loop = false;
    ctx.current_func_name = NULL;

    // Initialize built-in functions (Ifj.*)
    init_builtins(&ctx.global_tab);

    
    // --- 1st PASS: Function definition lookup (including Getters and Setters) ---
    
    ast_statement_node* current = root->start;

    // If the program is wrapped in a class (standard IFJ25 structure)
    if (current != NULL && current->type == STA_CLASS) {
        class_node* cls = (class_node*)current;
        // Functions are inside the class block
        if (cls->block != NULL) {
            if (cls->block->type == STA_BLOCK) {
                current = ((block_node*)cls->block)->statement_list;
            } else {
                // If parser returns statement list directly (less common but possible)
                current = cls->block; 
            }
        } else {
            current = NULL; // Empty class
        }
    }

    // Now 'current' points to the list of functions inside the Program class
    ast_statement_node* func_iterator = current; 
    
    while (func_iterator != NULL) {
        
        // Process regular FUNCTION
        if (func_iterator->type == STA_FUNC) {
            function_node* func = (function_node*)func_iterator;
            char* name = func->name_token.rt->str; 
            
            if (symtable_search(ctx.global_tab, name)) {
                fprintf(stderr, "Error: Redefinition of function '%s'\n", name);
                exit(SEM_REDEFINITION_FUNC); 
            }
            
            ST_data func_data;
            memset(&func_data, 0, sizeof(ST_data));
            func_data.item_type = ST_FUNCT;
            func_data.is_initialized = true; 
            func_data.funct_info.param_count = count_params(func->params);
            func_data.funct_info.is_defined = true;
            func_data.data_type = DT_NULL; 
            func_data.name = name;

            symtable_insert(&ctx.global_tab, name, func_data);
        }
        
        // Process GETTER (function without parameters)
        else if (func_iterator->type == STA_GETTER) {
            getter_node* get = (getter_node*)func_iterator;
            char* name = get->name_token.rt->str;

            if (symtable_search(ctx.global_tab, name)) {
                fprintf(stderr, "Error: Redefinition of getter '%s'\n", name);
                exit(SEM_REDEFINITION_FUNC); 
            }

            ST_data func_data;
            memset(&func_data, 0, sizeof(ST_data));
            func_data.item_type = ST_GETTER; // Important: Type is GETTER
            func_data.is_initialized = true;
            func_data.funct_info.param_count = 0; // Getters have no parameters
            func_data.funct_info.is_defined = true;
            func_data.data_type = DT_NULL;
            func_data.name = name;

            symtable_insert(&ctx.global_tab, name, func_data);
        }

        // Process SETTER (function with one parameter)
        else if (func_iterator->type == STA_SETTER) {
            setter_node* set = (setter_node*)func_iterator;
            char* name = set->name_token.rt->str;

            if (symtable_search(ctx.global_tab, name)) {
                fprintf(stderr, "Error: Redefinition of setter '%s'\n", name);
                exit(SEM_REDEFINITION_FUNC); 
            }

            ST_data func_data;
            memset(&func_data, 0, sizeof(ST_data));
            func_data.item_type = ST_SETTER; // Important: Type is SETTER
            func_data.is_initialized = true;
            func_data.funct_info.param_count = 1; // Setters always have 1 parameter
            func_data.funct_info.is_defined = true;
            func_data.data_type = DT_NULL;
            func_data.name = name;

            symtable_insert(&ctx.global_tab, name, func_data);
        }

        func_iterator = func_iterator->next;
    }

    // Check for existence of main() function
    // Must exist and have 0 parameters
    ST_data* main_data = symtable_search(ctx.global_tab, "main");
    if (main_data == NULL) {
        fprintf(stderr, "Error: Missing main function.\n");
        exit(SEM_UNDEFINED_VAR); // According to specification error 3
    }
    if (main_data->funct_info.param_count != 0) {
        fprintf(stderr, "Error: Function main must not have parameters.\n");
        // There could be discussion about error code, but typically 3 is used (undefined "correct" main)
        exit(SEM_UNDEFINED_VAR); 
    }


    // --- 2nd PASS: Building function bodies (Statement checking) ---
    
    program_node_ext* new_root = (program_node_ext*)create_program_node_ext();
    new_root->symtab = ctx.global_tab; 
    
    ast_statement_node* content_start = root->start;
    
    // Same "drill-down" logic as in 1st pass
    if (content_start != NULL && content_start->type == STA_CLASS) {
        class_node* cls = (class_node*)content_start;
        if (cls->block != NULL) {
            if (cls->block->type == STA_BLOCK) {
                content_start = ((block_node*)cls->block)->statement_list;
            } else {
                content_start = cls->block; 
            }
        } else {
            content_start = NULL; // Empty class
        }
    }

    // Now send directly the list of functions to the builder
    new_root->start = build_statement_list(content_start, &ctx);

    scope_stack_dispose(&ctx.local_stack);

    return new_root;
}