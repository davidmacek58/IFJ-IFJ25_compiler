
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

program_node_ext* run_semantic_analysis(program_node* root) {
    if (!root) return NULL;

    semantic_context_t ctx; 
    symtable_init(&ctx.global_tab);
    
    // ... (inicializace stacku a builtins zůstává stejná) ...
    if (!scope_stack_init(&ctx.local_stack)) {
        fprintf(stderr, "Interní chyba: Selhala inicializace zásobníku.\n");
        exit(SEM_INTERNAL_ERROR);
    }
    ctx.inside_loop = false;
    ctx.current_func_name = NULL;
    init_builtins(&ctx.global_tab);

    // --- OPRAVA ZAČÍNÁ ZDE ---
    
    ast_statement_node* current = root->start;

    // 1. KROK: Pokud je program obalen ve třídě (což v IFJ25 je), musíme dovnitř
    if (current != NULL && current->type == STA_CLASS) {
        class_node* cls = (class_node*)current;
        // Funkce jsou uvnitř bloku třídy
        if (cls->block != NULL && cls->block->type == STA_BLOCK) {
            current = ((block_node*)cls->block)->statement_list;
        } else {
            // Pokud parser vrací seznam příkazů přímo v cls->block (neobalený v STA_BLOCK)
            current = cls->block; 
        }
    }

    // 2. KROK: Průchod definicemi funkcí (Pass 1)
    // Nyní už 'current' ukazuje na seznam funkcí uvnitř třídy
    ast_statement_node* func_iterator = current; 
    while (func_iterator != NULL) {
        // Zde přidej i STA_GETTER a STA_SETTER, jak jsem zmiňoval dříve
        if (func_iterator->type == STA_FUNC) {
            function_node* func = (function_node*)func_iterator;
            char* name = func->name_token.rt->str; 
            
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
            func_data.data_type = DT_NULL; // Nebo DT_NONE, zatím neřešíme návratový typ
            func_data.name = name;

            symtable_insert(&ctx.global_tab, name, func_data);
        }
        // ... sem patří else if pro GETTER a SETTER ...

        func_iterator = func_iterator->next;
    }

    // Kontrola existence main()
    if (symtable_search(ctx.global_tab, "main") == NULL) {
        fprintf(stderr, "Chyba: Chybí funkce main.\n");
        exit(SEM_UNDEFINED_VAR); // Dle zadání chyba 3
    }

    // 3. KROK: Sestavení těla (Pass 2)
    // Předáváme 'root->start', builder se musí umět poprat s tím, že tam je Class.
    // ALE: ast_builder_ext.c (build_statement) už má case STA_CLASS, takže to projde!
    // Jen musíme zajistit, že build_statement_list se zavolá na správný začátek.
    
    program_node_ext* new_root = (program_node_ext*)create_program_node_ext();
    new_root->symtab = ctx.global_tab; 
    
    // Zde je to v pořádku, builder projde Program -> Class -> Block -> Functions
    new_root->start = build_statement_list(root->start, &ctx);

    scope_stack_dispose(&ctx.local_stack);
    return new_root;
}