
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: semantic_analyzer.c
*Autori: xkolaca00 (Adam Koláček),
*/

#include "semantic_analyzer.h"
#include "semantic_context.h"
#include "builtins.h"
#include "ast_builder_ext.h"
#include "semantic_errors.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h> // Potřeba pro memset

// Pomocná funkce pro spočítání parametrů v definici funkce
static int count_params(ast_param_node* params) {
    int count = 0;
    while (params != NULL) {
        count++;
        params = params->next;
    }
    return count;
}

/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: semantic_analyzer.c
*Autori: xkolaca00 (Adam Koláček),
*/

#include "semantic_analyzer.h"
#include "semantic_context.h"
#include "builtins.h"
#include "ast_builder_ext.h"
#include "semantic_errors.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h> 

// ... (funkce count_params zůstává stejná) ...

program_node_ext* run_semantic_analysis(program_node* root) {
    if (!root) return NULL;

    semantic_context_t ctx; 
    symtable_init(&ctx.global_tab);
    
    if (!scope_stack_init(&ctx.local_stack)) {
        fprintf(stderr, "Interní chyba: Selhala inicializace zásobníku.\n");
        exit(SEM_INTERNAL_ERROR);
    }
    
    ctx.inside_loop = false;
    ctx.current_func_name = NULL;

    init_builtins(&ctx.global_tab);

    ast_statement_node* current = root->start;
    while (current != NULL) {
        if (current->type == STA_FUNC) {
            function_node* func = (function_node*)current;
            
            // --- OPRAVA ZDE ---
            // Musíme dereferencovat pointer 'rt' abychom se dostali k 'str'
            char* name = func->name_token.rt->str; 
            // ------------------

            if (symtable_search(ctx.global_tab, name)) {
                fprintf(stderr, "Chyba: Redefinice funkce '%s'\n", name);
                exit(SEM_REDEFINITION_FUNC); 
            }
            
            ST_data func_data;
            memset(&func_data, 0, sizeof(ST_data));
            
            func_data.item_type = ST_FUNCT;
            func_data.is_initialized = true; 
            func_data.funct_info.param_count = count_params(func->params);
            func_data.funct_info.is_defined = true;
            func_data.name = name;

            symtable_insert(&ctx.global_tab, name, func_data);
        }
        current = current->next;
    }

    program_node_ext* new_root = (program_node_ext*)create_program_node_ext();
    new_root->symtab = ctx.global_tab; 
    new_root->start = build_statement_list(root->start, &ctx);

    scope_stack_dispose(&ctx.local_stack);

    return new_root;
}