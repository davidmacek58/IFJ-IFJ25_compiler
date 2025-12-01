/*
* Projekt: IFJ25 Compiler
* Soubor: semantic_analyzer.c
* Autori: xkolaca00 (Adam Koláček)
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
    
    // Inicializace zásobníku rámců
    if (!scope_stack_init(&ctx.local_stack)) {
        fprintf(stderr, "Interní chyba: Selhala inicializace zásobníku.\n");
        exit(SEM_INTERNAL_ERROR);
    }
    
    ctx.inside_loop = false;
    ctx.current_func_name = NULL;

    // Inicializace vestavěných funkcí (Ifj.*)
    init_builtins(&ctx.global_tab);

    
    // --- 1. PRŮCHOD: Hledání definic funkcí (včetně Getterů a Setterů) ---
    
    ast_statement_node* current = root->start;

    // Pokud je program obalen ve třídě (standardní struktura IFJ25)
    if (current != NULL && current->type == STA_CLASS) {
        class_node* cls = (class_node*)current;
        // Funkce jsou uvnitř bloku třídy
        if (cls->block != NULL) {
            if (cls->block->type == STA_BLOCK) {
                current = ((block_node*)cls->block)->statement_list;
            } else {
                // Pokud parser vrací seznam příkazů přímo (méně obvyklé, ale možné)
                current = cls->block; 
            }
        } else {
            current = NULL; // Prázdná třída
        }
    }

    // Nyní 'current' ukazuje na seznam funkcí uvnitř třídy Program
    ast_statement_node* func_iterator = current; 
    
    while (func_iterator != NULL) {
        
        // Zpracování běžné FUNKCE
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
            func_data.data_type = DT_NULL; 
            func_data.name = name;

            symtable_insert(&ctx.global_tab, name, func_data);
        }
        
        // Zpracování GETTERU (funkce bez parametrů)
        else if (func_iterator->type == STA_GETTER) {
            getter_node* get = (getter_node*)func_iterator;
            char* name = get->name_token.rt->str;

            if (symtable_search(ctx.global_tab, name)) {
                fprintf(stderr, "Chyba: Redefinice getteru '%s'\n", name);
                exit(SEM_REDEFINITION_FUNC); 
            }

            ST_data func_data;
            memset(&func_data, 0, sizeof(ST_data));
            func_data.item_type = ST_GETTER; // Důležité: Typ je GETTER
            func_data.is_initialized = true;
            func_data.funct_info.param_count = 0; // Gettery nemají parametry
            func_data.funct_info.is_defined = true;
            func_data.data_type = DT_NULL;
            func_data.name = name;

            symtable_insert(&ctx.global_tab, name, func_data);
        }

        // Zpracování SETTERU (funkce s jedním parametrem)
        else if (func_iterator->type == STA_SETTER) {
            setter_node* set = (setter_node*)func_iterator;
            char* name = set->name_token.rt->str;

            if (symtable_search(ctx.global_tab, name)) {
                fprintf(stderr, "Chyba: Redefinice setteru '%s'\n", name);
                exit(SEM_REDEFINITION_FUNC); 
            }

            ST_data func_data;
            memset(&func_data, 0, sizeof(ST_data));
            func_data.item_type = ST_SETTER; // Důležité: Typ je SETTER
            func_data.is_initialized = true;
            func_data.funct_info.param_count = 1; // Settery mají vždy 1 parametr
            func_data.funct_info.is_defined = true;
            func_data.data_type = DT_NULL;
            func_data.name = name;

            symtable_insert(&ctx.global_tab, name, func_data);
        }

        func_iterator = func_iterator->next;
    }

    // Kontrola existence funkce main()
    // Musí existovat a mít 0 parametrů
    ST_data* main_data = symtable_search(ctx.global_tab, "main");
    if (main_data == NULL) {
        fprintf(stderr, "Chyba: Chybí funkce main.\n");
        exit(SEM_UNDEFINED_VAR); // Dle zadání chyba 3
    }
    if (main_data->funct_info.param_count != 0) {
        fprintf(stderr, "Chyba: Funkce main nesmí mít parametry.\n");
        // Zde může být diskuze o chybovém kódu, ale obvykle se bere 3 (nedefinovaná "správná" main)
        exit(SEM_UNDEFINED_VAR); 
    }


    // --- 2. PRŮCHOD: Sestavení těl funkcí (Kontrola příkazů) ---
    
    program_node_ext* new_root = (program_node_ext*)create_program_node_ext();
    new_root->symtab = ctx.global_tab; 
    
    // Zde předáváme celý strom. ast_builder_ext (funkce build_statement) 
    // se postará o průchod strukturou Program -> Class -> Block -> Functions
    new_root->start = build_statement_list(root->start, &ctx);

    scope_stack_dispose(&ctx.local_stack);

    return new_root;
}