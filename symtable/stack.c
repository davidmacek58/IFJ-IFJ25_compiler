/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: stack.c
*Autori: xmacekd00 (David Macek),
*/

#include "stack.h"
#include <stdio.h>

bool scope_stack_init(scope_stack_t *s)
{   
    int capacity = INIT_CAP;
    if(!s) return false;
    //alloc stack
    s->items = (symtable_t*)malloc(sizeof(symtable_t)*capacity);
    if(!s->items) return false;
    //empty stack
    s->top=-1;
    s->capacity=capacity;
    return true;
}

/*
*@brief doubles the capacity of stack
*@param *s stack
*@return true is success, else false 
*/
static bool stack_double_capacity(scope_stack_t *s)
{
    if(!s) return false;
    //alloc new array
    symtable_t *items = (symtable_t*)malloc(sizeof(symtable_t)*s->capacity*2);
    if(!items) return false;
    //copy items
    for(int i =0; i<s->capacity;i++)
    {
        items[i]=s->items[i];
    }
    //free prev stack
    free(s->items);
    //update stack capacity and array
    s->items=items;
    s->capacity*=2;
    return true;
}

bool scope_stack_push(scope_stack_t *s,symtable_t scope)
{
    if(!s || !s->items) {fprintf(stderr,"no stack or stack item\n");return false;}
    //stack is full
    if(s->top+1>= s->capacity)
    {
        bool no_err = stack_double_capacity(s);
        if(!no_err) {fprintf(stderr,"double size error\n");return false;}
    }
    //create scope and push it
    s->top++;
    s->items[s->top]=scope;
    return true;
}

void scope_stack_pop(scope_stack_t *s)
{
    if(!s || s->top<0) return;
    //pop last item
    symtable_t st = s->items[s->top];
    s->items[s->top]=NULL;
    s->top--;
    symtable_dispose(&st);
}

symtable_t *scope_stack_top(scope_stack_t *s)
{
    if(!s || s->top<0 || s->top >= s->capacity) return NULL;
    //return last-added item
    return &s->items[s->top];
}

bool scope_stack_is_empty(scope_stack_t *s)
{
    if(!s)return true;

    return s->top<0;
}

void scope_stack_dispose(scope_stack_t *s)
{
    if(!s) return;
    //loop through items and dispose all bvs trees
    for(int i=0;i<=s->top;i++)
    {
        symtable_t st = s->items[i];
        s->items[i]=NULL;
        symtable_dispose(&st);
    }
    //free stack array
    free(s->items);
    s->items=NULL;
    return;
}