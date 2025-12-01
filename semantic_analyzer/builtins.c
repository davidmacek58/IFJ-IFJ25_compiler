/*
 * Project: IFJ25 Compiler
 * File: builtins.c
 * Author: xkolaca00 (Adam Kolacek)
 */

#include "builtins.h"
#include <string.h>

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
    add_builtin(global_tab, "Ifj.read_str", 0, DT_STRING);
    add_builtin(global_tab, "Ifj.read_num", 0, DT_NUMBER);
    add_builtin(global_tab, "Ifj.write", 1, DT_NULL);
    add_builtin(global_tab, "Ifj.floor", 1, DT_NUMBER);
    add_builtin(global_tab, "Ifj.str", 1, DT_STRING);
    add_builtin(global_tab, "Ifj.length", 1, DT_NUMBER);
    add_builtin(global_tab, "Ifj.substring", 3, DT_STRING);
    add_builtin(global_tab, "Ifj.strcmp", 2, DT_NUMBER);
    add_builtin(global_tab, "Ifj.ord", 2, DT_NUMBER);
    add_builtin(global_tab, "Ifj.chr", 1, DT_STRING);
    add_builtin(global_tab, "Ifj.read_bool", 0, DT_BOOL);
}