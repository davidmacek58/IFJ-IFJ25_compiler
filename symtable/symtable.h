/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: symtable.h
*Autori: xmacekd00 (David Macek),
*/

#include <stdbool.h>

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
    ST_data data;
    t_node *left;
    t_node *right;
}t_node;

/*
*@brief function sets the value of pointer to NULL
*@param **tree pointer to the root pointer
*/
void bvs_init(t_node **tree);

/*
*@brief function searches for the node with given key
*@param *tree root pointer of the tree
*@param *key searched key
*@param **data pointer to the data content of searched node 
*@return true if node exists, else false 
*/
bool bvs_search(t_node *tree, char *key, ST_data **data);

/*
*@brief delete all nodes and free all allocated items
*@param **tree pointer to the root pointer
*/
void bvs_dispose(t_node **tree);
