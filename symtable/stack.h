/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: stack.h
*Autori: xmacekd00 (David Macek),
*/
#include "symtable.h"

typedef struct{
    symtable_t *items;
    int top;
    int capacity;
}scope_stack_t;

#define INIT_CAP 4

/*
*@brief initialize scope_stack_t structure with capacity=4
*@param *s stack
*@return true- no error,    false- error
*/
bool scope_stack_init(scope_stack_t *s);

/*
*@brief doubles the capacity of stack
*@param *s stack
*@return true is success, else false 
*/
static bool stack_double_capacity(scope_stack_t *s);

/*
*@brief create new scope and push it
*@param *s stack
*@return true if success, else false
*/
bool scope_stack_push(scope_stack_t *s,symtable_t scope);

/*
*@brief pop item from the stack
*@param *s stack
*/
void scope_stack_pop(scope_stack_t *s);

/*
*@brief return pointer to the scope on the top of the stack
*@param *s stack
*@return pointer to the scope on the top of the stack
*/
symtable_t *scope_stack_top(scope_stack_t *s);

/*
*@brief figures out if stack is empty
*@param *s stack
*@return true - stack is empty;  false - stack is not empty
*/
bool scope_stack_is_empty(scope_stack_t *s);

/*
*@brief remove and dealloc all data and memory
*@param *s stack
*/
void scope_stack_dispose(scope_stack_t *s);