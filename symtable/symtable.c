/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: symtable.c
*Autori: xmacekd00 (David Macek),
*/

#include "symtable.h"
#include <string.h>

void bvs_init(t_node **tree)
{
    *tree = NULL;
}

bool bvs_search(t_node *tree, char *key, ST_data **data)
{
    if(!tree) return false;
    //keys are equal
    if(strcmp(tree->key,key)==0)
    {
        //load data
        *data = &tree->data;
        return true;
    }
    //searched key is lesser then tree key, search in left subtree
    else if(strcmp(key,tree->key)<0) return bvs_search(tree->left,key,data);
    //searched key is greater then tree key, search in right subtree
    else return bvs_search(tree->right,key,data);
    return false;
}


//TODO: spravna dealokace
void bvs_dispose(t_node **tree)
{
    if((*tree)!=NULL || tree !=NULL)
    {
        bvs_dispose(&(*tree)->left);
        bvs_dispose(&(*tree)->right);
        //dealokace dat
        tree=NULL;
    }
}