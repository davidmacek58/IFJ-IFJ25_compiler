/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: symtable_tests.c
*Autori: xmacekd00 (David Macek),
*/

#include <stdio.h>

#include "stack.h"
#include "symtable.h"
#include <string.h>

bool init_data(ST_data *data)
{
    //data->name=(char*)malloc(strlen(name)+1);
    //if(!data->name) return false;

    //strcpy(data->name,name);
    data->data_type=DT_BOOL;
    data->is_initialized=true;
    data->item_type=ST_LOCAL_VAR;
    return true;
}

int stack_init_test(scope_stack_t *stack)
{
    int stack_passed=0;
    bool no_err = scope_stack_init(stack); //init stack (capacity=4)
    if(!no_err) return stack_passed;

    if(stack->capacity==INIT_CAP) stack_passed++;
    else {printf("wrong init capacity\n"); return stack_passed;}

    if(stack->top==-1) stack_passed++;
    else {printf("wrong init stack top\n"); return stack_passed;}

    if(stack->items) stack_passed++;
    else {printf("init malloc failed"); return stack_passed;}

    return stack_passed;
}

int stack_push_test(scope_stack_t *stack)
{
    ST_data data;
    //load to the structure some data
    if(!init_data(&data)) return 0;

    for(int i=0;i<4;i++)
    {
        symtable_t scope=NULL;
        symtable_init(&scope);

         //insert new node to symtable
        if(!symtable_insert(&scope,"abc",data)) {printf("%d)symtable insert error\n",i+1); return 0;}
        //push new scope
        if(!scope_stack_push(stack,scope)) {printf("%d)stack push error\n",i+1); return 0;}
        //check top, is empty and ther info
        if(stack->top!=i) {printf("%d)stack top error \n",i+1); return 0;}
        if(scope_stack_is_empty(stack)) {printf("%d)push failed \n",i+1); return 0;}

        symtable_t *top_scope = scope_stack_top(stack);
        if(*top_scope != scope) {printf("%d)wrong insertioin \n",i+1); return 0;}
    }
    printf("SUCCESSFUL\n");
    printf("\n3)TEST CASE: FULL STACK PUSH\n");

    symtable_t scope=NULL;
    symtable_init(&scope);

    //insert new node to symtable
    if(!symtable_insert(&scope,"abc",data)) {printf("%d)symtable insert error\n",4+1); return 0;}
    //push new scope
    if(!scope_stack_push(stack,scope)) {printf("%d)stack push error\n",4+1); return 0;}
    //check top, is empty and ther info
    if(stack->top!=4) {printf("%d)stack top error \n",4+1); return 0;}
    if(scope_stack_is_empty(stack)) {printf("%d)push failed \n",4+1); return 0;}
    if(stack->capacity!=8) {printf("enlarge size error\n");return 0;}

    symtable_t *top_scope = scope_stack_top(stack);
    if(*top_scope != scope) {printf("%d)wrong insertioin \n",4+1); return 0;}
    return 1;
}

int stack_pop_test(scope_stack_t *stack)
{
    int prev_top=stack->top;
    int prev_cap=stack->capacity;
    scope_stack_pop(stack);

    if(stack->top!=prev_top-1) {printf("top did not decrement\n");return 0;}
    if(stack->items[stack->top+1]!=NULL) {printf("stack prev top is not NULL \n");return 0;}
    if(stack->capacity!=prev_cap) {printf("capacity changed \n");return 0;}

    for(int i = 0;i<4;i++) scope_stack_pop(stack);
    if(!scope_stack_is_empty(stack)) {printf("not empty stack\n");return 0;}

    printf("SUCCESSFUL\n");
    printf("\n5)TEST CASE: POP EMPTY\n");
    scope_stack_pop(stack);

    return 1;
    
}

int stack_top_test(scope_stack_t *stack)
{
    symtable_t *top = scope_stack_top(stack);
    if(top!=NULL) {printf("wrong top\n");return 0;}
    return 1;
}
//=======================================================================================================================
//SYMTABLE TESTS SYMTABLE TESTS   SYMTABLE TESTS   SYMTABLE TESTS   SYMTABLE TESTS   SYMTABLE TESTS   SYMTABLE TESTS

int symtab_init_test(symtable_t *table)
{
    symtable_init(table);

    if((*table)!=NULL) {printf("symtable init error \n"); return 0;}

    return 1;
}

void symtable_empty_tests(symtable_t *table)
{
    printf("2)TEST CASE: EMPTY SEARCH\n");
    bool found = symtable_search(*table,"abc");
    if(found) {printf("FAILED\n\n"); return;}
    printf("SUCCESSFUL\n\n");

    printf("3)TEST CASE: DELETE EMPTY\n");
    symtable_delete(table,"abc");
    printf("SUCCESSFUL\n\n");

    printf("4)TEST CASE: EMPTY DISPOSE\n");
    symtable_dispose(table);
    printf("SUCESSFUL\n\n");
    return;
}

ST_data make_data(item_type it, data_type dt, int frame_index)
{
    ST_data data;
    data.data_type=dt;
    data.item_type = it;
    data.frame_index=frame_index;
    data.is_initialized=true;
    data.funct_info.is_defined=false;
    data.funct_info.param_count=0;
    return data;
}

int symtab_insert_test(symtable_t *table)
{
    ST_data root_data = make_data(ST_LOCAL_VAR,DT_BOOL,6);
    printf("    5.1)INSERT FIRST NODE\n");
    if(!symtable_insert(table,"k",root_data)) {printf("symtab insert error\n"); return 0;}

    if(strcmp("k",(*table)->key)!=0) {printf("wrong node key\n"); return 0;}
    if(strcmp((*table)->data->name,(*table)->key)!=0) {printf("name not matching key\n"); return 0;}

    if((*table)->left != NULL|| (*table)->right!=NULL) {printf("after first insertion, lptr/rptr is not NULL\n"); return 0;}

    if((*table)->data->data_type!=DT_BOOL) {printf("wrong data type\n"); return 0;}
    if((*table)->data->item_type!=ST_LOCAL_VAR) {printf("wrong item type\n"); return 0;}
    if((*table)->data->frame_index!=6) {printf("wrong frame index\n"); return 0;}
    if((*table)->data->funct_info.is_defined!=false) {printf("wrong funct info\n"); return 0;}
    if((*table)->data->funct_info.param_count!=0) {printf("wrong param count\n"); return 0;}
    if((*table)->height!=1) {printf("wrong height\n"); return 0;}
    printf("    SUCCESS\n");

    //insertion of left child
    ST_data ldata = make_data(ST_FUNCT_PARAM,DT_NULL,1);
    printf("    5.2)TEST CASE: INSERT LEFT CHILD\n");
    if(!symtable_insert(table,"f",ldata)) {printf("symtab second insert error\n"); return 0;}

    if(strcmp("f",(*table)->left->key)!=0) {printf("second insertion failed\n"); return 0;}

    if((*table)->height!=2) {printf("wrong root height update\n"); return 0;}
    printf("    SUCCESS\n");

    //update rootptr
    printf("    5.3)TEST CASE: UPDATE ROOT PTR DATA\n");
    ST_data updated_data = make_data(ST_GETTER,DT_NULL,0);

    if(!symtable_insert(table,"k",updated_data)) {printf("symtab second insert error\n"); return 0;}

    if(strcmp("k",(*table)->key)!=0) {printf("wrong node key\n"); return 0;}
    if(strcmp((*table)->data->name,(*table)->key)!=0) {printf("name not matching key\n"); return 0;}

    if((*table)->left == NULL|| (*table)->right!=NULL) {printf("after update lptr is lost, or rptr is not NULL\n"); return 0;}

    if((*table)->data->data_type!=DT_NULL) {printf("data type did not update\n"); return 0;}
    if((*table)->data->item_type!=ST_GETTER) {printf("item type did not update\n"); return 0;}
    if((*table)->data->frame_index!=0) {printf("frame index did not update\n"); return 0;}
    
    if((*table)->height!=2) {printf("wrong height\n"); return 0;}
    printf("    SUCCESS\n");

    //insert another left child -> test rebalancing of LL situation

    printf("    5.4)INSERT ANOTHER LEFT CHILD - REBALANCING LL SITUATION\n");

    if(!symtable_insert(table,"b",ldata)) {printf("symtab second insert error\n"); return 0;}
    //now rootptr should be key "f", left child "b" and right child "k"

    if(strcmp("f",(*table)->key)!=0) {printf("LL rebalancing failed\n"); return 0;}
    if(strcmp("b",(*table)->left->key)!=0) {printf("LL rebalancing failed\n"); return 0;}
    if(strcmp("k",(*table)->right->key)!=0) {printf("LL rebalancing failed\n"); return 0;}

    if((*table)->height!=2) {printf("wrong height after rebalance\n"); return 0;}
    if((*table)->left->height!=1) {printf("wrong height after rebalance\n"); return 0;}
    if((*table)->right->height!=1) {printf("wrong height after rebalance\n"); return 0;}

    printf("    SUCCESS\n");

    //delete left child
    symtable_delete(table,"b");
    //insert another right child to test rebalancing of RR situation

    printf("    5.5)INSERT ANOTHER RIGHT CHILD - REBALANCING RR SITUATION\n");

    if(!symtable_insert(table,"o",ldata)) {printf("symtab second insert error\n"); return 0;}
    //now rootptr should be key "K", left child "f" and right child "o"

    if(strcmp("k",(*table)->key)!=0) {printf("LL rebalancing failed\n"); return 0;}
    if(strcmp("f",(*table)->left->key)!=0) {printf("LL rebalancing failed\n"); return 0;}
    if(strcmp("o",(*table)->right->key)!=0) {printf("LL rebalancing failed\n"); return 0;}

    if((*table)->height!=2) {printf("wrong height after rebalance\n"); return 0;}
    if((*table)->left->height!=1) {printf("wrong height after rebalance\n"); return 0;}
    if((*table)->right->height!=1) {printf("wrong height after rebalance\n"); return 0;}

    printf("    SUCCESS\n");


    //delete right child
    symtable_delete(table,"o");
    //insert another right child to test rebalancing of RR situation

    printf("    5.6)INSERT RIGHT CHILD TO LEFT CHILD - REBALANCING LR SITUATION\n");

    if(!symtable_insert(table,"h",ldata)) {printf("symtab second insert error\n"); return 0;}
    //now rootptr should be key "h", left child "f" and right child "k"

    if(strcmp("h",(*table)->key)!=0) {printf("LR rebalancing failed\n"); return 0;}
    if(strcmp("f",(*table)->left->key)!=0) {printf("LR rebalancing failed\n"); return 0;}
    if(strcmp("k",(*table)->right->key)!=0) {printf("LR rebalancing failed\n"); return 0;}

    if((*table)->height!=2) {printf("wrong height after rebalance\n"); return 0;}
    if((*table)->left->height!=1) {printf("wrong height after rebalance\n"); return 0;}
    if((*table)->right->height!=1) {printf("wrong height after rebalance\n"); return 0;}

    printf("    SUCCESS\n");

    //delete left child
    symtable_delete(table,"f");
    //insert another right child to test rebalancing of RR situation

    printf("    5.7)INSERT LEFT CHILD TO RIGHT CHILD - REBALANCING RL SITUATION\n");

    if(!symtable_insert(table,"j",ldata)) {printf("symtab second insert error\n"); return 0;}
    //now rootptr should be key "j", left child "h" and right child "k"

    if(strcmp("j",(*table)->key)!=0) {printf("RL rebalancing failed\n"); return 0;}
    if(strcmp("h",(*table)->left->key)!=0) {printf("RL rebalancing failed\n"); return 0;}
    if(strcmp("k",(*table)->right->key)!=0) {printf("RL rebalancing failed\n"); return 0;}

    if((*table)->height!=2) {printf("wrong height after rebalance\n"); return 0;}
    if((*table)->left->height!=1) {printf("wrong height after rebalance\n"); return 0;}
    if((*table)->right->height!=1) {printf("wrong height after rebalance\n"); return 0;}

    printf("    SUCCESS\n");



    return 1;
}

int symtab_search_test(symtable_t *table)
{
    //h-j-k

    ST_data *found = symtable_search(*table,"j");
    if(found==NULL) {printf("not found existing node\n"); return 0;}
    
    if(strcmp(found->name,(*table)->data->name)!=0) {printf("not matching names\n"); return 0;}
    if(found->data_type != (*table)->data->data_type) {printf("not matching data type\n");return 0;}
    if(found->item_type != (*table)->data->item_type) {printf("not matching item type\n");return 0;}
    if(found->frame_index != (*table)->data->frame_index) {printf("not matching frame index\n");return 0;}
    if(found->funct_info.is_defined != (*table)->data->funct_info.is_defined) {printf("not matching funct info\n");return 0;}
    if(found->funct_info.param_count != (*table)->data->funct_info.param_count) {printf("not matching funct info\n");return 0;}

    ST_data d = make_data(ST_FUNCT,DT_NONE,0);
    ST_data d1 = make_data(ST_FUNCT,DT_NONE,1);
    ST_data d3 = make_data(ST_FUNCT,DT_NONE,2);
    ST_data d4 = make_data(ST_FUNCT,DT_NONE,3);
    ST_data d5 = make_data(ST_FUNCT,DT_NONE,4);

    if(!symtable_insert(table,"aa",d)) return 0;
    if(!symtable_insert(table,"ax",d1)) return 0;
    if(!symtable_insert(table,"ab",d3)) return 0;
    if(!symtable_insert(table,"aee",d4)) return 0;
    if(!symtable_insert(table,"aad",d5)) return 0;

    found= symtable_search(*table,"aee");
    if(!found) {printf("not found existing ndoe\n"); return 0;}

    if(found->frame_index!=3) {printf("wrong node data\n");return 0;}

    found= symtable_search(*table,"aeed");
    if(found) {printf("found not existing node\n"); return 0;}

    return 1;
}

int symtab_delete_test(symtable_t *table)
{
    printf("    7.1)TEST CASE: BASIC DELETE\n");
    symtable_delete(table,"aa");
    symtable_delete(table,"ax");
    symtable_delete(table,"ab");
    symtable_delete(table,"aee");
    symtable_delete(table,"aad");
    symtable_delete(table,"h");
    symtable_delete(table,"j");
    symtable_delete(table,"k");
    if((*table)!=NULL) {printf("tree should be empty\n"); return 0;}
    printf("    SUCCESS\n");

    //delete and rebalance LL
    printf("    7.2)TEST CASE: DELETE AND REBALANCE LL\n");
    ST_data d = make_data(ST_FUNCT,DT_NONE,0);
    if(!symtable_insert(table,"m",d)) return 0;
    if(!symtable_insert(table,"f",d)) return 0;
    if(!symtable_insert(table,"t",d)) return 0;
    if(!symtable_insert(table,"d",d)) return 0;

    symtable_delete(table,"t");

    if(strcmp("f",(*table)->key)!=0) {printf("LL rebalancing failed\n"); return 0;}
    if(strcmp("d",(*table)->left->key)!=0) {printf("LL rebalancing failed\n"); return 0;}
    if(strcmp("m",(*table)->right->key)!=0) {printf("LL rebalancing failed\n"); return 0;}

    printf("    SUCESS\n");

    //delete and rebalance RR
    printf("    7.3)TEST CASE: DELETE AND REBALANCE RR\n");
    if(!symtable_insert(table,"t",d)) return 0;

    if((*table)->height!=3) {printf("wrong height\n"); return 0;}
    symtable_delete(table,"d");

    if(strcmp("m",(*table)->key)!=0) {printf("RR rebalancing failed\n"); return 0;}
    if(strcmp("f",(*table)->left->key)!=0) {printf("RR rebalancing failed\n"); return 0;}
    if(strcmp("t",(*table)->right->key)!=0) {printf("RR rebalancing failed\n"); return 0;}

    printf("    SUCESS\n");

    //delete and rebalance LR
    printf("    7.4)TEST CASE: DELETE AND REBALANCE LR\n");
    
    if(!symtable_insert(table,"g",d)) return 0;
    

    symtable_delete(table,"t");

    if(strcmp("g",(*table)->key)!=0) {printf("LR rebalancing failed\n"); return 0;}
    if(strcmp("f",(*table)->left->key)!=0) {printf("LR rebalancing failed\n"); return 0;}
    if(strcmp("m",(*table)->right->key)!=0) {printf("LR rebalancing failed\n"); return 0;}

    printf("    SUCESS\n");

    //delete and rebalance RL
    printf("    7.5)TEST CASE: DELETE AND REBALANCE RL\n");
    
    if(!symtable_insert(table,"k",d)) return 0;

    symtable_delete(table,"f");

    if(strcmp("k",(*table)->key)!=0) {printf("RL rebalancing failed\n"); return 0;}
    if(strcmp("g",(*table)->left->key)!=0) {printf("RL rebalancing failed\n"); return 0;}
    if(strcmp("m",(*table)->right->key)!=0) {printf("RL rebalancing failed\n"); return 0;}

    printf("    SUCESS\n");

    return 1;
}


int main()
{
    printf("STACK TEST\n");
    printf("========================\n");
    printf("1)TEST CASE: STACK INIT\n");
    scope_stack_t stack;

    int max_stack_init_passed = 3;
    int stack_init_passed = stack_init_test(&stack);
    if(max_stack_init_passed==stack_init_passed) printf("SUCCESSFUL\n\n");
    else printf("FAILED\n");

    printf("2)TEST CASE: STACK PUSH\n");
    int stack_push_passed = stack_push_test(&stack);
    if(stack_push_passed!=0) printf("SUCCESSFUL\n\n");
    else printf("FAILED\n");

    printf("4)TEST CASE: STACK POP\n");
    int stack_pop_passed = stack_pop_test(&stack);
    if(stack_pop_passed!=0) printf("SUCCESSFUL\n\n");
    else printf("FAILED\n");
    
    printf("6)TEST CASE: EMPTY STACK TOP\n");
    int stack_top_passed = stack_top_test(&stack);
    if(stack_top_passed!=0) printf("SUCCESSFUL\n\n");
    else printf("FAILED\n");

//======================================================================

    scope_stack_dispose(&stack);
    printf("SYMTABLE TESTS\n");
    printf("=====================\n");
    
    symtable_t table=NULL;

    printf("1)TEST CASE: SYMTABLE INIT\n");
    int symtab_init_passed = symtab_init_test(&table);
    if(symtab_init_passed==1) printf("SUCCESSFUL\n\n");
    else printf("FAILED\n\n");

    symtable_empty_tests(&table);

    printf("5)TEST CASE: SYMTABLE INSERT\n");
    int symtab_insert_passed = symtab_insert_test(&table);
    if(symtab_insert_passed==1) printf("SUCCESSFUL\n\n");
    else printf("FAILED\n\n");

    printf("6)TEST CASE: SYMTABLE SEARCH\n");
    int symtab_search_passed = symtab_search_test(&table);
    if(symtab_search_passed==1) printf("SUCCESSFUL\n\n");
    else printf("FAILED\n\n");

    printf("7)TEST CASE: SYMTABLE DELETE\n");
    int symtab_delete_passed = symtab_delete_test(&table);
    if(symtab_delete_passed==1) printf("SUCCESSFUL\n\n");
    else printf("FAILED\n\n");

    

    symtable_dispose(&table);



    return 0;
}