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
            printf("KW_class\n");
            break;
        case TT_KW_if:
            printf("KW_if\n");
            break;
        case TT_KW_else:
            printf("KW_else\n");
            break;
        case TT_KW_is:
            printf("KW_is\n");
            break;
        case TT_KW_null:
            printf("KW_null\n");
            break;
        case TT_KW_return:
            printf("KW_return\n");
            break;
        case TT_KW_var:
            printf("KW_var\n");
            break;
        case TT_KW_while:
            printf("KW_while\n");
            break;
        case TT_KW_Ifj:
            printf("KW_Ifj\n");
            break;
        case TT_KW_static:
            printf("KW_static\n");
            break;
        case TT_KW_import:
            printf("KW_import\n");
            break;
        case TT_KW_for:
            printf("KW_for\n");
            break;
        case TT_KW_Num:
            printf("KW_Num\n");
            break;
        case TT_KW_String:
            printf("KW_String\n");
            break;
        case TT_KW_Null:
            printf("KW_Null\n");
            break;
        case TT_KW_TRUE:
            printf("KW_TRUE\n");
            break;
        case TT_KW_FALSE:
            printf("KW_FALSE\n");
            break;
        case TT_AND:
            printf("AND  ");
            break;
        case TT_ASSIGN:
            printf("ASSIGN  ");
            break;
        case TT_COMMA:
            printf("COMMA  ");
            break;
        case TT_DIV:
            printf("DIV  ");
            break;
        case TT_DOT:
            printf("DOT  ");
            break;
        case TT_END_OF_FILE:
            printf("EOF  ");
            break;
        case TT_EOL:
            printf("EOL  ");
            break;
        case TT_EQUAL:
            printf("EQUAL  ");
            break;
        case TT_FLOAT:
            printf("FLOAT  ");
            break;
        case TT_GLOBAL_ID:
            printf("GLOBAL_ID  ");
            break;
        case TT_GREATER:
            printf("GREATER  ");
            break;
        case TT_GREATER_EQ:
            printf("GREATER_EQ  ");
            break;
        case TT_HEX_UINT:
            printf("HEX_UINT  ");
            break;
        case TT_IFJ_FUNCTION:
            printf("IFJ_FUNCTION  ");
            break;
        case TT_INVALID:
            printf("INVALID  ");
            break;
        case TT_L_CURLY_BR:
            printf("{  ");
            break;
        case TT_LESSER:
            printf("<  ");
            break;
        case TT_LESSER_EQ:
            printf("<=  ");
            break;
        case TT_LOCAL_ID:
            printf("LOCAL_ID  ");
            break;
        case TT_LPAR:
            printf("(  ");
            break;
        case TT_MINUS:
            printf("-  ");
            break;
        case TT_MUL:
            printf("*  ");
            break;
        case TT_MULTI_LINE_STRING:
            printf("MULTI_LINE_STRING  ");
            break;
        case TT_NOT:
            printf("NOT  ");
            break;
        case TT_NOT_EQUAL:
            printf("!=  ");
            break;
        case TT_OR:
            printf("OR  ");
            break;
        case TT_PLUS:
            printf("+  ");
            break;
        case TT_R_CURLY_BR:
            printf("}  ");
            break;
        case TT_RPAR:
            printf(")  ");
            break;
        case TT_STRING:
            printf("STRING  ");
            break;
        case TT_UINT:
            printf("UINT  ");
            break;
    }
}

int test(char* inputs[], char* results[], int types[],int max_passed)
{
    int total_errors=0;
    token_t token;
    for(int i=0;i<max_passed;i++)
    {
        reader* reader=reader_init(string_as_file(inputs[i]));

        int err_code = get_token(&token,reader);
        printf("%d. test case: %d\n",i+1,i+1);
        if(types[i]==TT_INVALID) printf("Err_code: %d, expected: 1\n",err_code);
        else printf("Err_code: %d, expected: 0\n",err_code);
        
        printf("output type: ");
        print_token_type(token.type);
        printf("\n"); 
        printf("expected type:  ");
        print_token_type(types[i]);
        printf("\n");
        if(err_code && types[i]== TT_INVALID)
        {
            printf("PASSED\n\n");
            reader_dispose(reader);
            continue;
        }
        else if(err_code ||token.type!=types[i] || strcmp(token.rt->str,results[i])!=0)
        {
            printf("NOT PASSED!!\n\n");
            total_errors++;
        }
        else
        {
            printf("output string: %s\nexpected string: %s\n",token.rt->str,results[i]);
            printf("PASSED\n\n");
        } 
        raw_token_dispose(token.rt);
        //EOF
        err_code==get_token(&token,reader);
        if(err_code ||token.type!=TT_END_OF_FILE)
        {
            printf("%d. test error\n",i+1);
            printf("Err_code: %d, expected: 0\n",err_code);
            print_token_type(token.type);
            printf("expected:  EOF\n\n");
            total_errors++;
        }
        raw_token_dispose(token.rt);

        reader_dispose(reader);
    }
}
int main()
{
    printf("SPECIAL CHARACTER test:\n");
    printf("----------------------------------\n");
    int sc_test_cases=21;
    char* sc_inputs[] ={"+","-","*","/","<",">","<=",">=","==","=","&&","||","(",")","{","}",",",".","\n","!=","!"} ;
    int sc_types[] = {TT_PLUS,TT_MINUS,TT_MUL,TT_DIV,TT_LESSER,TT_GREATER,TT_LESSER_EQ,TT_GREATER_EQ,TT_EQUAL,TT_ASSIGN,TT_AND,TT_OR,TT_LPAR,TT_RPAR,TT_L_CURLY_BR,TT_R_CURLY_BR,TT_COMMA,TT_DOT,TT_EOL,TT_NOT_EQUAL,TT_NOT}; 
    //int sc_passed= test(sc_inputs,sc_inputs,sc_types,sc_test_cases);


    printf("LOCAL AND GLOBAL ID test:\n");
    printf("----------------------------------\n");
    int id_test_cases=6;
    char* id_inputs[] ={"figmen11","__abc","AbCdEfG1_2","__AbCdEfG1_2","___","Ifjabc",};
    int id_types[] = {TT_LOCAL_ID,TT_GLOBAL_ID,TT_LOCAL_ID,TT_GLOBAL_ID,TT_GLOBAL_ID,TT_LOCAL_ID};
    //int id_passed=test(id_inputs,id_inputs,id_types,id_test_cases);


    printf("IFJ function test:\n");
    printf("----------------------------------\n");
    int ifj_test_cases=6;
    char* ifj_inputs[] ={"Ifj.nevim","Ifj.Aa__123","Ifj   .   a","Ifj\t.\tidk","Ifj\n\t .  \t\nabc","Ifj.\nabc",};
    char* ifj_results[]={"Ifj.nevim","Ifj.Aa__123","Ifj.a","Ifj.idk","Ifj.abc","Ifj.abc",};
    int ifj_types[] = {TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION};
    //int ifj_passed=test(ifj_inputs,ifj_results,ifj_types,ifj_test_cases);

    printf("SINGLE LINE STRING test:\n");
    printf("----------------------------------\n");
    int string_test_cases=20;
    char* string_inputs[] ={"\"abc\"","\"\"","\"abc\\n\\t\\x41\"","\"\\x41\\x48\\x4F\\x4a\"","\"\"","\"\\\\\\\"\"","\"\\n\"",
    "\"\\r\"","\"\\t\"","\"\\x00\"","\"A\\x44 B\"","\"A\\nB\"","\"\\x5a\\x5A\"","\"abc\\r\\nxyz\"",
    "\"edge: \\t\\r\\n\\\"\\\\\"","\"\\xa\"","\"\\xZZ\"","\"\\q\"","\"abc\\ \"","\"idk"};
    char* string_results[]={"abc","","abc\n\tA","AHOJ","","\\\"","\n","\r","\t","\x00","AD B","A\nB","ZZ","abc\r\nxyz","edge: \t\r\n\"\\","",""};
    int string_types[] = {TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,
        TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_INVALID,TT_INVALID,TT_INVALID,TT_INVALID,TT_INVALID};
    //int string_passed=test(string_inputs,string_results,string_types,string_test_cases);

    printf("MULTI LINE STRING test:\n");
    printf("----------------------------------\n");
    int mstring_test_cases=2;
    char* mstring_inputs[] ={"\"\"\"mezera\\n\"\"\"",};
    char* mstring_results[]={"abc","","abc\n\tA","AHOJ","mezera\\n","ahoj","c\nc","\"\"\"  \nahoj\n   \"\"\"","\"\"\"\t\t  \nc\nc\n   \"\"\""};
    int mstring_types[] = {TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING};
    //int mstring_passed=test(mstring_inputs,mstring_results,mstring_types,mstring_test_cases);




    //printf("TOTAL PASSED: %d/%d\n",sc_passed+id_passed+ifj_passed,sc_test_cases+id_test_cases+ifj_test_cases);
    return 0;
}