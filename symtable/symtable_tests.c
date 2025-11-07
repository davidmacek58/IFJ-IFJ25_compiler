/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: symtable_tests.c
*Autori: xmacekd00 (David Macek),
*/

#include <stdio.h>

#include "stack.h"
#include "symtable.h"

int stack_init_test()
{
    int stack_passed=0;
    scope_stack_t stack; //declaration of scope stack
    bool no_err = scope_stack_init(&stack); //init stack (capacity=4)
    if(!no_err) return stack_passed;

    if(stack.capacity==INIT_CAP) stack_passed++;
    else {printf("wrong init capacity\n"); return stack_passed;}

    if(stack.top==-1) stack_passed++;
    else {printf("wrong init stack top\n"); return stack_passed;}

    if(stack.items) stack_passed++;
    else {printf("init malloc failed"); return stack_passed;}

    scope_stack_dispose(&stack);
    return stack_passed;
}
int main()
{
    printf("STACK TEST\n");
    printf("------------------------------------------------------\n");
    printf("TEST CASE: STACK INIT\n");
    int max_stack_init_passed = 3;
    max_stack_init_passed+=0;
    int stack_init_passed = stack_init_test();
    if(max_stack_init_passed==stack_init_passed) printf("SUCCESSFUL\n");

    



    printf("SYMTABLE TESTS\n");
    return 0;
}