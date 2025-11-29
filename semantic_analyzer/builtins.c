/*
 * Project: IFJ25 Compiler
 * File: builtins.c
 * Author: xkolaca00 (Adam Kolacek)
 */

#include "builtins.h"
#include <string.h>

/**
 * @brief Helper to register a built-in function into the symbol table.
 * Adapted for David's symtable interface.
 */
static void add_builtin(symtable_t* tab, char* name, int param_count, data_type ret_type) {
    ST_data data;
    
    memset(&data, 0, sizeof(ST_data));

    data.item_type = ST_IFJ_FUNCT;
    data.data_type = ret_type;
    data.is_initialized = true;
    
    data.funct_info.param_count = param_count;
    data.funct_info.is_defined = true;

    data.name = name; 

    symtable_insert(tab, name, data);
}

void init_builtins(symtable_t* global_tab) {
    // Note: DT_NONE is used where return type is varied or void (Null)
    
    // static Ifj.read_str() -> String | Null
    add_builtin(global_tab, "Ifj.read_str", 0, DT_STRING);

    // static Ifj.read_num() -> Num | Null
    add_builtin(global_tab, "Ifj.read_num", 0, DT_NUMBER);

    // static Ifj.write(term) -> Null
    add_builtin(global_tab, "Ifj.write", 1, DT_NULL);

    // static Ifj.floor(term: Num) -> Num
    add_builtin(global_tab, "Ifj.floor", 1, DT_NUMBER);

    // static Ifj.str(term) -> String
    add_builtin(global_tab, "Ifj.str", 1, DT_STRING);

    // static Ifj.length(s: String) -> Num
    add_builtin(global_tab, "Ifj.length", 1, DT_NUMBER);

    // static Ifj.substring(s: String, i: Num, j: Num) -> String | Null
    add_builtin(global_tab, "Ifj.substring", 3, DT_STRING);

    // static Ifj.strcmp(s1: String, s2: String) -> Num
    add_builtin(global_tab, "Ifj.strcmp", 2, DT_NUMBER);

    // static Ifj.ord(s: String, i: Num) -> Num
    add_builtin(global_tab, "Ifj.ord", 2, DT_NUMBER);

    // static Ifj.chr(i: Num) -> String
    add_builtin(global_tab, "Ifj.chr", 1, DT_STRING);

    add_builtin(global_tab, "Ifj.read_bool", 0, DT_BOOL);
}