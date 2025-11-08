/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: symtable.c
*Autori: xmacekd00 (David Macek),
*/

#include "symtable.h"
#include <string.h>

/*
*@brief function sets the value of pointer to NULL
*@param **tree pointer to the root pointer
*/
static void bvs_init(t_node **tree)
{
    *tree = NULL;
}

/*
*@brief function searches for the node with given key
*@param *tree root pointer of the tree
*@param *key searched key
*@param **data pointer to the data content of searched node 
*@return true if node exists, else false 
*/
static bool bvs_search(t_node *tree, char *key, ST_data **data)
{
    if(!tree) return false;
    //keys are equal
    int cmp =strcmp(key,tree->key); 
    if(cmp ==0)
    {
        //load data
        *data = tree->data;
        return true;
    }
    //searched key is lesser then tree key, search in left subtree
    else if(cmp<0) return bvs_search(tree->left,key,data);
    //searched key is greater then tree key, search in right subtree
    else return bvs_search(tree->right,key,data);
    return false;
}

/*
*@brief function creates node and initialize all data
*@param *key key of the new node
*@param *data data of the new node
*@return pointer to created node 
*/
static t_node* create_node(char *key, ST_data *data)
{
    //allocation of a new node
    t_node* new_node = (t_node*)malloc(sizeof(t_node));
    if(!new_node) return NULL;

    //init pointers to children
    new_node->left=NULL;
    new_node->right=NULL;
    new_node->height=1;

    //alloc memory for node key
    char * node_key = (char*)malloc(strlen(key)+1);
    if(!node_key) {free(new_node); return NULL;}

    //copy the key
    memcpy(node_key,key,strlen(key)+1);
    new_node->key=node_key;

    //alloc memory for node data
    ST_data *new_data = (ST_data*)malloc(sizeof(ST_data));
    if(!new_data){free(node_key); free(new_node);return NULL;}

    //data assign
    *new_data=*data;
    new_node->data=new_data;
    new_node->data->name=node_key;
    
    return new_node;
}

/*
*@brief recursive height of the tree
*@param node subtree with rootptr = node 
*@return height of the subtree with rootpr = node
*/
static int height(t_node* node)
{
    if(!node) return 0;
    int hl=height(node->left);
    int hr=height(node->right);
    if(hl>hr) return hl+1;
    else return hr+1;
}

/*
*@brief compare two numbers and return the greater one
*@param x first number
*@param y second number
*@return greter number
*/
static int max(int x, int y)
{
    if(x>y) return x;
    else return y;
}

/*
*@brief execute right rotation 
*@param *y rotation around node y
*@return rotated subtree
*/
static t_node* right_rotate(t_node *y)
{
    t_node* x=y->left;
    y->left=x->right;
    x->right=y;

    y->height=max(height(y->left),height(y->right))+1;
    x->height=max(height(x->left),height(x->right))+1;
    return x;
}

/*
*@brief execute left rotation 
*@param *y rotation around node y
*@return rotated subtree
*/
static t_node* left_rotate(t_node *y)
{
    t_node* x=y->right;
    y->right=x->left;
    x->left=y;

    y->height=max(height(y->left),height(y->right))+1;
    x->height=max(height(x->left),height(x->right))+1;
    return x;
}

/*
*@brief balance the tree 
*@param **tree pointer to root
*/
static void bvs_balance(t_node **tree)
{
    if(!tree || !(*tree)) return;
    //height of left and right subtree
    int hl=height((*tree)->left);
    int hr=height((*tree)->right);
    (*tree)->height=max(hr,hl)+1;

    int balance = hl-hr;
    //Critical node is heavy on the left side
    if(balance>1)
    {   
        int left_hl = height((*tree)->left->left);
        int left_hr = height((*tree)->left->right);
        int l_r_case = left_hl-left_hr;
        //LL- critical node is heavy on the left side and the left son is also heavy on the left side
        if(l_r_case>=0)
        {
            *tree=right_rotate(*tree);
            return;
        }
        //LR- critical node is heavy on the left side and the left son is heavy on the right side
        else
        {
            (*tree)->left=left_rotate((*tree)->left);
            *tree=right_rotate(*tree);
            return;
        }

    }
    //Critical node is heavy on the right side 
    if(balance<-1)
    {
        int right_hl = height((*tree)->right->left);
        int right_hr = height((*tree)->right->right);
        int l_r_case = right_hl-right_hr;
        //RR- critical node is heavy on the right side and the right son is heavy on the right side
        if(l_r_case<=0)
        {
            *tree=left_rotate(*tree);
            return;
        }
        //RL- critical node is heavy on the right side and the right son is heavy on the left side
        else
        {
            (*tree)->right=right_rotate((*tree)->right);
            *tree=left_rotate(*tree);
            return;
        }
    }
}

/*
*@brief insert node with key, or update data if key already exists 
*@param **tree rootptr
*@param *key key of inserted item
*@param data data of inserted item
*@return true-no error
*@return false- error occured
*/
static bool bvs_insert(t_node **tree, char *key, ST_data data)
{
    if(!tree || !key) return false;
    //empty tree
    if(!(*tree))
    {   //create node and return
        (*tree)=create_node(key,&data);
        if(!(*tree)) return false;
        return true;
    }

    int cmp=strcmp(key,(*tree)->key);
    //node exists,update data
    if(cmp==0)
    {
        *(*tree)->data=data;
        (*tree)->data->name=(*tree)->key;
        return true;
    }
    //inserted key is lesser than node tree 
    else if(cmp<0)
    {
        //insert in the left substree
        bool no_err = bvs_insert(&(*tree)->left,key,data);
        if(!no_err) return false;
    }
    //inserted key is greater than node tree
    else
    {   //insert in the right subtree
        bool no_err = bvs_insert(&(*tree)->right,key,data);
        if(!no_err) return false;
    }

    bvs_balance(tree);

    return true;
}

/*
*@brief replace the target node with the most right node in left subtree
*@param *target raplaced node
*@param **tree tree, where the function looks fot the rightmost node
*/

static void replace_by_rightmost(t_node *target, t_node **tree)
{
    if(!tree || !(*tree)) return;
    //rightmost node found 
    if((*tree)->right==NULL)
    {
        free(target->key);
        target->key=(*tree)->key;
        free(target->data);
        target->data=(*tree)->data;

        t_node * only_child=(*tree);
        (*tree)=only_child->left;
        free(only_child);
        return;
    }
    //search for the rightmost in right subtree
    else
    {
        replace_by_rightmost(target,&(*tree)->right);
        return;
    }
}

/*
*@brief delete node with given key
*@param **tree rooptr
*@param *key node with this key will be deleted if exists
*/

static void bvs_delete(t_node **tree, char *key)
{
    if(!tree || !(*tree)) return;

    int cmp=strcmp(key,(*tree)->key);
    //deleted item is in the left subtree
    if(cmp<0)
    {
        bvs_delete(&(*tree)->left,key);
    }
    //deleted item is in the right subtree
    else if(cmp>0)
    {
        bvs_delete(&(*tree)->right,key);
    }
    //current node is being deleted
    else
    {
        //no children case
        if((*tree)->left==NULL && (*tree)->right==NULL)
        {
            free((*tree)->data);
            free((*tree)->key);
            free((*tree));
            *tree=NULL;
            return;
        }
        //both children exists 
        else if((*tree)->right!=NULL && (*tree)->left !=NULL)
        {
            replace_by_rightmost(*tree,&(*tree)->left);
        }
        //only one child exists
        else
        {
            t_node *only_child=*tree;

            if((*tree)->left==NULL) *tree=(*tree)->right;
            else if((*tree)->right==NULL) *tree=(*tree)->left;

            free(only_child->data);
            free(only_child->key);
            free(only_child);
            only_child=NULL;
        }
    }
    
    if(!(*tree)) return;
    //rebalance
    bvs_balance(tree);
}

/*
*@brief delete all nodes and free all allocated items
*@param **tree pointer to the root pointer
*/

static void bvs_dispose(t_node **tree)
{
    if(tree !=NULL && (*tree)!=NULL)
    {
        bvs_dispose(&(*tree)->left);
        bvs_dispose(&(*tree)->right);
        if((*tree)->data) free((*tree)->data);
        if((*tree)->key) free((*tree)->key);
        free((*tree));
        *tree=NULL;
    }
}
//---------------symtable interface functions----------
void symtable_init(symtable_t *t)
{
    bvs_init(t);
}

void symtable_dispose(symtable_t *t)
{
    if(!t) return;
    bvs_dispose(t);
    *t=NULL;
}

ST_data *symtable_search(symtable_t t, char *name)
{
    ST_data *data=NULL;
    bool found = bvs_search(t,name,&data);
    if(found) return data;
    else return NULL;
}

bool symtable_insert(symtable_t *t, char *name, ST_data data)
{
    return bvs_insert(t,name,data);
}

void symtable_delete(symtable_t *t, char* name)
{
    bvs_delete(t,name);
}