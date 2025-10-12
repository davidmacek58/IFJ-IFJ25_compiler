/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: scanner_tests.c
*Autori: xmacekd00 (David Macek),
*/

#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include "scanner.c"

FILE* string_as_file(char * str)
{
    return fmemopen((void*)str,strlen(str),"r");
}

void print_token_type(token_type tt)
{
    switch(tt)
    {
        case TT_KW_class:
            printf("token type: KW_class\n");
            break;
        case TT_KW_if:
            printf("token type: KW_if\n");
            break;
        case TT_KW_else:
            printf("token type: KW_else\n");
            break;
        case TT_KW_is:
            printf("token type: KW_is\n");
            break;
        case TT_KW_null:
            printf("token type: KW_null\n");
            break;
        case TT_KW_return:
            printf("token type: KW_return\n");
            break;
        case TT_KW_var:
            printf("token type: KW_var\n");
            break;
        case TT_KW_while:
            printf("token type: KW_while\n");
            break;
        case TT_KW_Ifj:
            printf("token type: KW_Ifj\n");
            break;
        case TT_KW_static:
            printf("token type: KW_static\n");
            break;
        case TT_KW_import:
            printf("token type: KW_import\n");
            break;
        case TT_KW_for:
            printf("token type: KW_for\n");
            break;
        case TT_KW_Num:
            printf("token type: KW_Num\n");
            break;
        case TT_KW_String:
            printf("token type: KW_String\n");
            break;
        case TT_KW_Null:
            printf("token type: KW_Null\n");
            break;
        case TT_KW_TRUE:
            printf("token type: KW_TRUE\n");
            break;
        case TT_KW_FALSE:
            printf("token type: KW_FALSE\n");
            break;
        case TT_AND:
            printf("token type: AND  ");
            break;
        case TT_ASSIGN:
            printf("token type: ASSIGN  ");
            break;
        case TT_COMMA:
            printf("token type: COMMA  ");
            break;
        case TT_DIV:
            printf("token type: DIV  ");
            break;
        case TT_DOT:
            printf("token type: DOT  ");
            break;
        case TT_END_OF_FILE:
            printf("token type: EOF  ");
            break;
        case TT_EOL:
            printf("token type: EOL  ");
            break;
        case TT_EQUAL:
            printf("token type: EQUAL  ");
            break;
        case TT_FLOAT:
            printf("token type: FLOAT  ");
            break;
        case TT_GLOBAL_ID:
            printf("token type: GLOBAL_ID  ");
            break;
        case TT_GREATER:
            printf("token type: GREATER  ");
            break;
        case TT_GREATER_EQ:
            printf("token type: GREATER_EQ  ");
            break;
        case TT_HEX_UINT:
            printf("token type: HEX_UINT  ");
            break;
        case TT_IFJ_FUNCTION:
            printf("token type: IFJ_FUNCTION  ");
            break;
        case TT_INVALID:
            printf("token type: INVALID  ");
            break;
        case TT_L_CURLY_BR:
            printf("token type: {  ");
            break;
        case TT_LESSER:
            printf("token type: <  ");
            break;
        case TT_LESSER_EQ:
            printf("token type: <=  ");
            break;
        case TT_LOCAL_ID:
            printf("token type: LOCAL_ID  ");
            break;
        case TT_LPAR:
            printf("token type: (  ");
            break;
        case TT_MINUS:
            printf("token type: -  ");
            break;
        case TT_MUL:
            printf("token type: *  ");
            break;
        case TT_MULTI_LINE_STRING:
            printf("token type: MULTI_LINE_STRING  ");
            break;
        case TT_NOT:
            printf("token type: NOT  ");
            break;
        case TT_NOT_EQUAL:
            printf("token type: !=  ");
            break;
        case TT_OR:
            printf("token type: OR  ");
            break;
        case TT_PLUS:
            printf("token type: +  ");
            break;
        case TT_R_CURLY_BR:
            printf("token type: }  ");
            break;
        case TT_RPAR:
            printf("token type: )  ");
            break;
        case TT_STRING:
            printf("token type: STRING  ");
            break;
        case TT_UINT:
            printf("token type: UINT  ");
            break;
    }
}



int basic_test()
{   int total_errors=0;
    token_t token;
    printf("SPECIAL CHAR BASIC TESTS:\n");
    printf("----------------------------------\n");
    char* source_program = "+"
                            "-"
                            "*"
                            "/"
                            "<"
                            ">"
                            "<="
                            ">="
                            "==="
                            "&&"
                            "||"
                            "()"
                            "{}"
                            ","
                            "."
                            "\n"
                            "!=!"
                            "       ";

    reader* reader=reader_init(string_as_file(source_program));

    //plus
    int err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_PLUS)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: plus\n\n");
        total_errors++;
    }
    else printf("+ test passed\n");
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //minus
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_MINUS)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: minus\n\n");
        total_errors++;
    }
    else(printf("- test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //mul
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_MUL)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: mul\n\n");
        total_errors++;
    }
    else(printf("* test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //div
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_DIV)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: div\n\n");
        total_errors++;
    }
    else(printf("/ test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //lesser
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_LESSER)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: lesser\n\n");
        total_errors++;
    }
    else(printf("< test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //greater
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_GREATER)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: greater\n\n");
        total_errors++;
    }
    else(printf("> test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //lesser or equal
    err_code = get_token(&token,reader);
    if(err_code || token.type!=TT_LESSER_EQ)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: <=\n\n");
        total_errors++;
    }
    else(printf("<= test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //greater or equal
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_GREATER_EQ)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: >=\n\n");
        total_errors++;
    }
    else(printf(">= test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //is equal
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_EQUAL)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: ==\n\n");
        total_errors++;
    }
    else(printf("== test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //assignment
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_ASSIGN)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: =\n\n");
        total_errors++;
    }
    else(printf("= test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //AND
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_AND)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: &&\n\n");
        total_errors++;
    }
    else(printf("&& test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;
    
    //OR
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_OR)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: ||\n\n");
        total_errors++;
    }
    else(printf("|| test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //L PAR
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_LPAR)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: )\n\n");
        total_errors++;
    }
    else(printf("( test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //R PAR
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_RPAR)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: (\n\n");
        total_errors++;
    }
    else(printf(") test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //L curly br
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_L_CURLY_BR)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: {\n\n");
        total_errors++;
    }
    else(printf("{ test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //R curly br
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_R_CURLY_BR)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: }\n\n");
        total_errors++;
    }
    else(printf("} test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //coma
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_COMMA)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: COMMA\n\n");
        total_errors++;
    }
    else(printf(", test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //DOT
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_DOT)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: DOT\n\n");
        total_errors++;
    }
    else(printf(". test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //NEW LINE
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_EOL)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: EOL\n\n");
        total_errors++;
    }
    else(printf("new line test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //not equal
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_NOT_EQUAL)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: not equal\n\n");
        total_errors++;
    }
    else(printf("!= test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //NOT
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_NOT)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: NOT\n\n");
        total_errors++;
    }
    else(printf("! test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;

    //EOF
    err_code = get_token(&token,reader);
    if(err_code ||token.type!=TT_END_OF_FILE)
    {
        printf("Err_code: %d, expected: 0\n",err_code);
        print_token_type(token.type);
        printf("expeceted: EOF\n\n");
        total_errors++;
    }
    else(printf("eof test passed\n"));
    raw_token_dispose(token.rt);
    token.type=TT_INVALID;
    int max_passed=22;
    printf("\nPASSED: %d/%d\n",max_passed-total_errors,max_passed);

    printf("------------------------------------\n");

    reader_dispose(reader);
    return max_passed-total_errors;
}

int num_test()
{
    return 0;
}

int comment_test()
{
    return 0;
}

int string_test()
{
    return 0;
}

int main()
{   
    int bt_passed= basic_test();
    return 0;
}