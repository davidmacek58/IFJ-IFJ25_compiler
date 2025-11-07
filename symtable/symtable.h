/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: symtable.h
*Autori: xmacekd00 (David Macek),
*/
#ifndef SYMTABLE_H
#define SYMTABLE_H
#include <stdbool.h>
#include <stdlib.h>

typedef enum{
    ST_LOCAL_VAR,
    ST_GLOBAL_VAR,
    ST_FUNCT_PARAM,
    ST_GETTER,
    ST_SETTER,
    ST_FUNCT,
    ST_IFJ_FUNCT
}item_type;

typedef enum {
    DT_NONE,
    DT_NUMBER,
    DT_STRING,
    DT_NULL,
    DT_BOOL
}data_type;

typedef struct{
    int param_count;
    bool is_defined;
}funct_t;


typedef struct{
    char* name;
    item_type item_type;
    data_type data_type;
    int frame_index;
    bool is_initialized;
    funct_t funct_info;
}ST_data;

typedef struct tnode
{
    char *key;
    ST_data *data;
    struct tnode *left;
    struct tnode *right;
    int height;
}t_node;

typedef t_node* symtable_t;



//------------------------symtable interface funtions-------

/*
*@brief function sets the value of pointer to NULL
*@param **tree pointer to the root pointer
*/
void symtable_init(symtable_t *t);

/*
*@brief delete all nodes and free all allocated items
*@param **tree pointer to the root pointer
*/
void symtable_dispose(symtable_t *t);

/*
*@brief function searches for the node with given key
*@param *t root pointer of the tree
*@param *name searched key
*@return true if node exists, else false 
*/
ST_data *symtable_search(symtable_t t, char *name);

/*
*@brief function searches for the node with given key
*@param *t root pointer of the tree
*@param *name searched name
*@param **data pointer to the data content of searched node 
*@return true if node exists, else false 
*/
bool symtable_insert(symtable_t *t, char *name, ST_data data);

/*
*@brief delete node with given key
*@param **t rooptr
*@param *name node with this name will be deleted if exists
*/
void symtable_delete(symtable_t *t, char* name);

#endif // SYMTABLE_H
