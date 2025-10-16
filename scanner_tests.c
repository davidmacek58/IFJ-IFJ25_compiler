/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: scanner_tests.c
*Autori: xmacekd00 (David Macek),
*/

#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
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
        if(i==11)
        {
            int x=1;
        }
        reader* reader=reader_init(string_as_file(inputs[i]));

        int err_code = get_token(&token,reader);
    
        if(err_code && types[i]== TT_INVALID)
        {
            
            reader_dispose(reader);
            continue;
        }
        else if(err_code ||token.type!=types[i] || strcmp(token.rt->str,results[i])!=0)
        {
            printf("%d. test case: %d\n",i+1,i+1);
            if(types[i]==TT_INVALID) printf("Err_code: %d, expected: 1\n",err_code);
            else printf("Err_code: %d, expected: 0\n",err_code);
            printf("output type: ");
            print_token_type(token.type);
            printf("\n"); 
            printf("expected type:  ");
            print_token_type(types[i]);
            printf("\n");
            printf("expected string: %s\n",results[i]);
            if(!token.rt || !token.rt->str)printf("output string: \\0 \n");
            else printf("output string: %s\n",token.rt->str);
            printf("NOT PASSED!!\n\n");
            total_errors++;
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
            
        }
        raw_token_dispose(token.rt);

        reader_dispose(reader);
    }
    printf("PASSED : %d/%d\n",max_passed-total_errors,max_passed);
    printf("----------------------------------\n\n");
    return max_passed-total_errors;
}

int complex_test(char* input,char* results[],int types[])
{
    int total_errors=0;
    token_t token;
    reader* reader=reader_init(string_as_file(input));
    bool should_end = false;
    int i =0;
    while(!should_end)
    {
        int err_code=get_token(&token,reader);
        //printf("expected string: %s\n",results[i]);
        //printf("output string: %s\n",token.rt->str);

        if(err_code ||token.type!=types[i] || strcmp(token.rt->str,results[i])!=0)
        {
            printf("%d. test case: %d\n",i+1,i+1);
            if(types[i]==TT_INVALID) printf("Err_code: %d, expected: 1\n",err_code);
            else printf("Err_code: %d, expected: 0\n",err_code);
            printf("output type: ");
            print_token_type(token.type);
            printf("\n"); 
            printf("expected type:  ");
            print_token_type(types[i]);
            printf("\n");
            printf("expected string: %s\n",results[i]);
            if(!token.rt || !token.rt->str)printf("output string: \\0 \n");
            else printf("output string: %s\n",token.rt->str);
            printf("NOT PASSED!!\n\n");
            total_errors++;
            return 0;
        }
        if(token.type==TT_END_OF_FILE) should_end=true;
        raw_token_dispose(token.rt);
        i++;
    }

    printf("SUCESS\n");
    return 0;
}

int test_test(char* inputs[], char* results[], int types[],int max_passed)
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
            printf("expected string: %s\n",results[i]);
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
    int sc_passed= test(sc_inputs,sc_inputs,sc_types,sc_test_cases);


    printf("LOCAL AND GLOBAL ID test:\n");
    printf("----------------------------------\n");
    int id_test_cases=6;
    char* id_inputs[] ={"figmen11","__abc","AbCdEfG1_2","__AbCdEfG1_2","___","Ifjabc",};
    int id_types[] = {TT_LOCAL_ID,TT_GLOBAL_ID,TT_LOCAL_ID,TT_GLOBAL_ID,TT_GLOBAL_ID,TT_LOCAL_ID};
    int id_passed=test(id_inputs,id_inputs,id_types,id_test_cases);


    printf("IFJ function test:\n");
    printf("----------------------------------\n");
    int ifj_test_cases=6;
    char* ifj_inputs[] ={"Ifj.nevim","Ifj.Aa__123","Ifj   .   a","Ifj\t.\tidk","Ifj\n\t .  \t\nabc","Ifj.\nabc",};
    char* ifj_results[]={"Ifj.nevim","Ifj.Aa__123","Ifj.a","Ifj.idk","Ifj.abc","Ifj.abc",};
    int ifj_types[] = {TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION};
    int ifj_passed=test(ifj_inputs,ifj_results,ifj_types,ifj_test_cases);

    printf("SINGLE LINE STRING test:\n");
    printf("----------------------------------\n");
    int string_test_cases=20;
    char* string_inputs[] ={"\"abc\"", //abc
                            "\"\"",  // empty string
                            "\"abc\\n\\t\\x41\"", //abc\n\tA
                            "\"\\x41\\x48\\x4F\\x4a\"", //AHOJ
                            "\"\"", //empty string
                            "\"\\\\\\\"\"", //"\"
                            "\"\\n\"", //new line
                            "\"\\r\"", //\r
                            "\"\\t\"", //\t
                            "\"\\x00\"", //NULL
                            "\"A\\x44 B\"", //AD B
                            "\"A\\nB\"", //A\nB
                            "\"\\x5a\\x5A\"", //ZZ
                            "\"abc\\r\\nxyz\"", //abc\r\nxyz
                            "\"edge: \\t\\r\\n\\\"\\\\\"", //edge: \t\r\n""\"
                            "\"\\xa\"",  //invalid hex
                            "\"\\xZZ\"", //invalid hex
                            "\"\\q\"", //invalid escape
                            "\"abc\\ \"", //invalid no escape char
                            "\"idk"}; //invalid, no closing quote
    char* string_results[]={"abc","","abc\n\tA","AHOJ","","\\\"","\n","\r","\t","\x00","AD B","A\nB","ZZ","abc\r\nxyz","edge: \t\r\n\"\\","",""};
    int string_types[] = {TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,
        TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_STRING,TT_INVALID,TT_INVALID,TT_INVALID,TT_INVALID,TT_INVALID};
    int string_passed=test(string_inputs,string_results,string_types,string_test_cases);

    printf("MULTI LINE STRING test:\n");
    printf("----------------------------------\n");
    int mstring_test_cases=10;
    char* mstring_inputs[] ={"\"\"\"pes\"\"\"",
                             "\"\"\"p\ne\ns\"\"\"",
                             "\"\"\"   \t\nab\n\"\"\"",
                             "\"\"\"a\nb\n   \t\n\"\"\"",
                             "\"\"\"\na\nb\n\"\"\"",
                             "\"\"\"A \\n B\\x22\"\"\"",
                             "\"\"\"cauvec \\\"cauvec\\\" \"\"\"",
                             "\"\"\"   \n\t  \n\"\"\"",
                             "\"\"\"A\nB\nC\"\"\"",
                             "\"\"\"A\nB" //invalid
                            };
    char* mstring_results[]={"pes","p\ne\ns","ab","a\nb\n   \t","a\nb","A \\n B\\x22","cauvec \\\"cauvec\\\" ","\t  ","A\nB\nC",""};
    int mstring_types[] = {TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_INVALID};
    int mstring_passed=test(mstring_inputs,mstring_results,mstring_types,mstring_test_cases);

    printf("UINT,HEX,FLOAT test:\n");
    printf("----------------------------------\n");

    int num_test_cases = 24;

    char* num_inputs[] = {
                        //valid INT
                        "0",
                        "7",
                        "1234567890",
                        //invalid int
                        "00",
                        "01",
                        "0009",
                        //valid hex
                        "0x0",
                        "0xFF",
                        "0x7f",
                        "0x00AF",
                        //invalid hex
                        "0x",
                        "0xG",
                        "0xZ",
                        //valid float without exponent
                        "0.0",
                        "10.5",
                        "3.14159",
                        //invalid float
                        "00.5",
                        "5.",
                        //valid float with exponent
                        "1e3",
                        "1E+3",
                        "1E-3",
                        "10.0e0",
                        "0.25e+0004",
                        //invalid float exponent
                        "1e",
                        "1e+",
                        "1e-"};

    char* num_results[] = {"0","7","1234567890","","","","0x0","0xFF","0x7f","0x00AF","","","","0.0","10.5","3.14159","","","1e3","1e+3","1e-3","10.0e0","0.25e+0004","","",""};
    int num_types[] = {TT_UINT,TT_UINT,TT_UINT,TT_INVALID,TT_INVALID,TT_INVALID,TT_HEX_UINT,TT_HEX_UINT,TT_HEX_UINT,TT_HEX_UINT,TT_INVALID,TT_INVALID,TT_INVALID,
                   TT_FLOAT,TT_FLOAT,TT_FLOAT,TT_INVALID,TT_INVALID,TT_FLOAT,TT_FLOAT, TT_FLOAT,TT_FLOAT,TT_FLOAT,TT_INVALID,TT_INVALID,TT_INVALID};
    int num_passed=test(num_inputs,num_results,num_types,num_test_cases);
    

    printf("COMMENTS test:\n");
    printf("----------------------------------\n");

    int comm_test_cases = 12;

    char* comm_inputs[] = {
                            //1-single line comment + EOL
                            "// comment\n",
                            //2-single line comment + EOF
                            "// something",
                            //3-single line commet + white spaces
                            "// comment\n\t\n",
                            //4-multi line comment
                            "/* figmen */",
                            //5-nested multi line comment
                            "/* a /* b */ c */",
                            //6-invalid nested comment
                            "/* a /* asd /* adonmir */ end */x",
                            //7-multi line comment + eof
                            "/* something */",
                            //8-invalid - not closed multi line comment
                            "/* invalid",
                            //9-invalid nested comment without closing /*
                            "/* a /* b */",
                            //10-new line in multi line comment
                            "/*\n*/",
                            //11-comments and new lines
                            "//cmt\n/*x*/\n\n\t\n",
                            //12-two multi line comments + new line
                            "/*x*//*y*/\n"};  

    char* comm_results[] = {"\n","\n","\n","\n","\n","","\n","","\n","\n","\n","\n"};

    int comm_types[] = {TT_EOL,TT_EOL,TT_EOL,TT_EOL,TT_EOL,TT_INVALID,TT_EOL,TT_INVALID,
                    TT_INVALID,TT_EOL,TT_EOL,TT_EOL};
    int comm_passed=test(comm_inputs,comm_results,comm_types,comm_test_cases);
    

    int max_points = num_test_cases+string_test_cases+ifj_test_cases+id_test_cases+sc_test_cases+comm_test_cases;
    int earned_points= num_passed+string_passed+ifj_passed+id_passed+sc_passed+comm_passed;
    printf("TOTAL SCORE: %d/%d\n",earned_points,max_points);


    printf("COMPLEX IFJ25 PROGRAM test:\n");
    printf("----------------------------------\n");

    char *program1 = "figmen11 = 0xAF + 3// comment\n"
                          "__abc = \"A\\nB\"\n"
                          "// koment\n"
                          "a = \"\"\"d\nivnej s\\tr\"ing\n\"\"\"\n"
                          "b = 10.5e-2\n"
                          "/* asd /* das */ apdo */ c\n"
                          "d// trailing\n"
                          "0x1Z\n"
                          "\"text\\\\x41\"\n"
                          "// EOF comment";
    char *prg_results1[] =  {"figmen11","=","0xAF","+","3","\n", //1-6
                        "__abc","=","A\nB","\n",  //7-10
                        "a","=","d\nivnej s\\tr\"ing","\n", //11-14
                        "b","=","10.5e-2","\n",  //15-18
                        "c","\n", //19-20
                        "d","\n",
                        "0x1","Z","\n",
                        "text\\x41","\n",""};

    int prg_types1[] = {TT_LOCAL_ID,TT_ASSIGN,TT_HEX_UINT,TT_PLUS,TT_UINT,TT_EOL,
                   TT_GLOBAL_ID,TT_ASSIGN,TT_STRING,TT_EOL,
                   TT_LOCAL_ID,TT_ASSIGN,TT_MULTI_LINE_STRING,TT_EOL,
                   TT_LOCAL_ID,TT_ASSIGN,TT_FLOAT,TT_EOL,
                   TT_LOCAL_ID,TT_EOL,
                   TT_LOCAL_ID,TT_EOL,
                   TT_HEX_UINT,TT_LOCAL_ID,TT_EOL,
                   TT_STRING,TT_EOL,TT_END_OF_FILE};

    int cmp_test = complex_test(program1,prg_results1,prg_types1);
   return 0;
}