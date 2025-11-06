/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: symtable.h
*Autori: xmacekd00 (David Macek),
*/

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
    t_node *left;
    t_node *right;
    int height;
}t_node;

typedef t_node* symtable_t;

/*
*@brief function sets the value of pointer to NULL
*@param **tree pointer to the root pointer
*/
static void bvs_init(t_node **tree);

/*
*@brief function creates node and initialize all data
*@param *key key of the new node
*@param *data data of the new node
*@return pointer to created node 
*/
static t_node* create_node(char *key, ST_data *data);

/*
*@brief recursive height of the tree
*@param node subtree with rootptr = node 
*@return height of the subtree with rootpr = node
*/
static int height(t_node* node);

/*
*@brief compare two numbers and return the greater one
*@param x first number
*@param y second number
*@return greter number
*/
static int max(int x, int y);

/*
*@brief execute right rotation 
*@param *y rotation around node y
*@return rotated subtree
*/
static t_node* right_rotate(t_node *y);

/*
*@brief execute left rotation 
*@param *y rotation around node y
*@return rotated subtree
*/
static t_node* left_rotate(t_node *y);

/*
*@brief balance the tree 
*@param **tree pointer to root
*/
static void bvs_balance(t_node **tree);

/*
*@brief insert node with key, or update data if key already exists 
*@param **tree rootptr
*@param *key key of inserted item
*@param data data of inserted item
*@return true-no error
*@return false- error occured
*/
static bool bvs_insert(t_node **tree, char *key, ST_data data);

/*
*@brief replace the target node with the most right node in left subtree
*@param *target raplaced node
*@param **tree tree, where the function looks fot the rightmost node
*/
static void replace_by_rightmost(t_node *target, t_node **tree);

/*
*@brief delete node with given key
*@param **tree rooptr
*@param *key node with this key will be deleted if exists
*/
static void bvs_delete(t_node **tree, char *key);

/*
*@brief function searches for the node with given key
*@param *tree root pointer of the tree
*@param *key searched key
*@param **data pointer to the data content of searched node 
*@return true if node exists, else false 
*/
static bool bvs_search(t_node *tree, char *key, ST_data **data);

/*
*@brief delete all nodes and free all allocated items
*@param **tree pointer to the root pointer
*/
static void bvs_dispose(t_node **tree);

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
