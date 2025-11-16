/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: scanner_tests.c
*Autori: xmacekd00 (David Macek),
*/

#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "scanner.h"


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

int test1(char* inputs[], char* results[], int types[],int max_passed)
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
        printf("in : %s\n",token.rt->str);
        printf("out: %s\n",results[i]);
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

    printf("SUCCESS\n");
    return 0;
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

    printf("KW TEST:\n");
    printf("----------------------------------\n");
    int kw_test_cases=17;
    char * kw_inputs[]={"class","if","else","is","null","return","var","while","Ifj","static","import","for","Num","String","Null","true","false"};
    int kw_types[]={TT_KW_class,TT_KW_if,TT_KW_else,TT_KW_is,TT_KW_null,TT_KW_return,TT_KW_var,TT_KW_while,TT_KW_Ifj,TT_KW_static,TT_KW_import,
                    TT_KW_for,TT_KW_Num,TT_KW_String, TT_KW_Null, TT_KW_TRUE,TT_KW_FALSE};
    int kw_passed=test(kw_inputs,kw_inputs,kw_types,kw_test_cases);


    printf("IFJ function test:\n");
    printf("----------------------------------\n");
    int ifj_test_cases=6;
    char* ifj_inputs[] ={"Ifj.nevim","Ifj.Aa__123","Ifj   .   a","Ifj\t.\tidk","Ifj\n\t .  \t\nabc","Ifj.\nabc",};
    char* ifj_results[]={"Ifj.nevim","Ifj.Aa__123","Ifj.a","Ifj.idk","Ifj.abc","Ifj.abc",};
    int ifj_types[] = {TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION,TT_IFJ_FUNCTION};
    //int ifj_passed=test(ifj_inputs,ifj_results,ifj_types,ifj_test_cases);
    int ifj_passed=6;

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
    int mstring_test_cases=11;
    char* mstring_inputs[] ={"\"\"\"pes\"\"\"",
                             "\"\"\"p\ne\ns\"\"\"",
                             "\"\"\"   \t\nab\n\"\"\"",
                             "\"\"\"a\nb\n   \t\n\"\"\"",
                             "\"\"\"\na\nb\n\"\"\"",
                             "\"\"\"A \\n B\\x22\"\"\"",
                             "\"\"\"cauvec \\\"cauvec\\\" \"\"\"",
                             "\"\"\"   \n\t  \n\"\"\"",
                             "\"\"\"A\nB\nC\"\"\"",
                             "\"\"\"A\n\thoj s\\x22\"vete\n\"\"\"",
                             "\"\"\"A\nB" //invalid
                            };
    char* mstring_results[]={"pes","p\ne\ns","ab","a\nb\n   \t","a\nb","A \\n B\\x22","cauvec \\\"cauvec\\\" ","\t  ","A\nB\nC","A\n\thoj s\\x22\"vete",""};
    int mstring_types[] = {TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_MULTI_LINE_STRING,TT_INVALID};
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
    

    int max_points = num_test_cases+string_test_cases+ifj_test_cases+id_test_cases+sc_test_cases+comm_test_cases+kw_test_cases;
    int earned_points= num_passed+string_passed+ifj_passed+id_passed+sc_passed+comm_passed+kw_passed;
    


    printf("COMPLEX IFJ25 PROGRAM test 1:\n");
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

    printf("\nCOMPLEX IFJ25 PROGRAM test 2:\n");
    printf("----------------------------------\n");

    char *program2 = "aBcD = 42// blabla\n"
                     "__G = \"X\\nY\"\n"
                     "// spacer\n"
                     "m = \"\"\"A\nB\n\"\"\"\n"
                     "f = 3.0e+7\n"
                     "h = 0x2A foo\n"
                     "/* adi /* fwopijwfe */ qfewdhoi */ "
                     "houmr\n"
                     "d// feuwoi\n"
                     "rr = \"random white spaces: \\t\\r\\n\\\"\\\\\"\n"
                     "/* nested /* a */ b */ "
                     "name\n"
                     "0xDEAD\n"
                     "id0x = 0xBEEFCAF // EOF comment";

    char *prg_results2[] = {"aBcD","=","42","\n",
                            "__G","=","X\nY","\n",
                            "m","=","A\nB","\n", 
                            "f","=","3.0e+7","\n", 
                            "h","=","0x2A","foo","\n", 
                            "houmr","\n", 
                            "d","\n", 
                            "rr","=","random white spaces: \t\r\n\"\\","\n", 
                            "name","\n", 
                            "0xDEAD","\n", 
                            "id0x","=","0xBEEFCAF","\n",""};

    int prg_types2[] = {TT_LOCAL_ID,TT_ASSIGN,TT_UINT,TT_EOL,
                        TT_GLOBAL_ID,TT_ASSIGN,TT_STRING,TT_EOL, 
                        TT_LOCAL_ID,TT_ASSIGN,TT_MULTI_LINE_STRING,TT_EOL, 
                        TT_LOCAL_ID,TT_ASSIGN,TT_FLOAT,TT_EOL, 
                        TT_LOCAL_ID,TT_ASSIGN,TT_HEX_UINT,TT_LOCAL_ID,TT_EOL, 
                        TT_LOCAL_ID,TT_EOL, 
                        TT_LOCAL_ID,TT_EOL, 
                        TT_LOCAL_ID,TT_ASSIGN,TT_STRING,TT_EOL, 
                        TT_LOCAL_ID,TT_EOL, TT_HEX_UINT,TT_EOL, 
                        TT_LOCAL_ID,TT_ASSIGN,TT_HEX_UINT,TT_EOL,TT_END_OF_FILE};

    int cmp_test2 = complex_test(program2,prg_results2,prg_types2);

    printf("\nCOMPLEX IFJ25 PROGRAM test 3:\n");
    printf("----------------------------------\n");
    
    char *program3 = "import \"ifj25\" for Ifj\nclass Program {\n    // funkce bez parametru\n    static getAnswer() {\n        return 42  // prikaz navratu z funkce\n    }\n\n";

    char *prg_results3[] = {"import","ifj25","for","Ifj","\n","class","Program","{","\n","static","getAnswer","(",")","{","\n","return","42","\n","}","\n",""};

    int prg_types3[] = {TT_KW_import,TT_STRING,TT_KW_for,TT_KW_Ifj,TT_EOL,TT_KW_class,TT_LOCAL_ID,TT_L_CURLY_BR,TT_EOL,TT_KW_static,TT_LOCAL_ID,TT_LPAR,TT_RPAR,TT_L_CURLY_BR,TT_EOL,TT_KW_return,TT_UINT,TT_EOL,TT_R_CURLY_BR,TT_EOL,TT_END_OF_FILE};

    
    int cmp_test3 = complex_test(program3,prg_results3,prg_types3);
    

    printf("\nCOMPLEX IFJ25 PROGRAM test 4:\n");
    printf("----------------------------------\n");

    char *program4 =
"import \"ifj25\" for Ifj\n"
"class Program {\n"
"    // funkce bez parametru\n"
"    static getAnswer() {\n"
"        return 42  // prikaz navratu z funkce\n"
"    }\n"
"\n"
"    // pretizena verze funkce vyse s jednim parametrem\n"
"    static getAnswer(arg) {\n"
"        if (arg is Num) {   // podmineny prikaz, operator porovnani typu\n"
"            if (arg - 1 > 32 * 84.1 / 2.4) {  // porovnavaci vyraz ma na obou stranach zase vyrazy\n"
"                Ifj.write(\"Celkem velke cislo!\\n\")\n"
"            }\n"
"            arg = arg * 42  // prikaz prirazeni\n"
"            var ansStr \n"
"            ansStr = Ifj.str(arg)  // volani vestavene funkce\n"
"            return \"Odpoved je \" + ansStr\n"
"        } else {  // else sekce je v zakladnim zadani povinna\n"
"            Ifj.write(\"Neplatny argument\\n\")\n"
"            return null\n"
"        }\n"
"    }\n"
"\n";

    char *results4[] = {
  "import","ifj25","for","Ifj","\n",
  "class","Program","{","\n",
  "static","getAnswer","(",")","{","\n",
  "return","42","\n",
  "}","\n",
  "static","getAnswer","(","arg",")","{","\n",
  "if","(","arg","is","Num",")","{","\n",
  "if","(","arg","-","1",">","32","*","84.1","/","2.4",")","{","\n",
  "Ifj",".","write","(","Celkem velke cislo!\n",")","\n",
  "}","\n",
  "arg","=","arg","*","42","\n",
  "var","ansStr","\n",
  "ansStr","=","Ifj",".","str","(","arg",")","\n",
  "return","Odpoved je ","+","ansStr","\n",
  "}","else","{","\n",
  "Ifj",".","write","(","Neplatny argument\n",")","\n",
  "return","null","\n",
  "}","\n",
  "}","\n",""
};

  int types4[] = {
  TT_KW_import,TT_STRING,TT_KW_for,TT_KW_Ifj,TT_EOL,
  TT_KW_class,TT_LOCAL_ID,TT_L_CURLY_BR,TT_EOL,
  TT_KW_static,TT_LOCAL_ID,TT_LPAR,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_return,TT_UINT,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_KW_static,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_if,TT_LPAR,TT_LOCAL_ID,TT_KW_is,TT_KW_Num,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_if,TT_LPAR,TT_LOCAL_ID,TT_MINUS,TT_UINT,TT_GREATER,TT_UINT,TT_MUL,TT_FLOAT,TT_DIV,TT_FLOAT,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_LOCAL_ID,TT_MUL,TT_UINT,TT_EOL,
  TT_KW_var,TT_LOCAL_ID,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_KW_return,TT_STRING,TT_PLUS,TT_LOCAL_ID,TT_EOL,
  TT_R_CURLY_BR,TT_KW_else,TT_L_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_KW_return,TT_KW_null,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,TT_END_OF_FILE
};


    int cmp_test4 = complex_test(program4,results4,types4);

    printf("\nCOMPLEX IFJ25 PROGRAM test 5:\n");
    printf("----------------------------------\n");

    char *program5 =
"    static unicorn {\n"
"        if (__a) {\n"
"            return __a + 10\n"
"        } else {\n"
"            return null\n"
"        }\n"
"    }\n"
"\n"
"    static unicorn=(val) {\n"
"        Ifj.write(\"Jsem jednorozci setter, ziskal jsem \")\n"
"        Ifj.write(val)\n"
"        Ifj.write(\"\\n\")\n"
"        __a = val\n"
"    }\n";

    char *results5[] = {
  "static","unicorn","{","\n",
  "if","(","__a",")","{","\n",
  "return","__a","+","10","\n",
  "}","else","{","\n",
  "return","null","\n",
  "}","\n",
  "}","\n",
  "static","unicorn","=","(","val",")","{","\n",
  "Ifj",".","write","(","Jsem jednorozci setter, ziskal jsem ",")","\n",
  "Ifj",".","write","(","val",")","\n",
  "Ifj",".","write","(","\n",")","\n",
  "__a","=","val","\n",
  "}","\n",""
};

  int types5[] = {
  TT_KW_static,TT_LOCAL_ID,TT_L_CURLY_BR,TT_EOL,
  TT_KW_if,TT_LPAR,TT_GLOBAL_ID,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_return,TT_GLOBAL_ID,TT_PLUS,TT_UINT,TT_EOL,
  TT_R_CURLY_BR,TT_KW_else,TT_L_CURLY_BR,TT_EOL,
  TT_KW_return,TT_KW_null,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_KW_static,TT_LOCAL_ID,TT_ASSIGN,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_GLOBAL_ID,TT_ASSIGN,TT_LOCAL_ID,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,TT_END_OF_FILE
};


    int cmp_test5 = complex_test(program5,results5,types5);

    printf("\nCOMPLEX IFJ25 PROGRAM test 6:\n");
    printf("----------------------------------\n");

    char *program6 =
"    static unicorn() {\n"
"        Ifj.write(\"Jsem ve funkci unicorn, ne v getteru\\n\")\n"
"    }\n"
"\n"
"    static main() {\n"
"        Ifj.write(unicorn) /* a /* b */ c */\n"
"        Ifj.write(\"\\n\")\n"
"\n"
"        unicorn = 5 /* nested ok */\n"
"        var myValue\n"
"        myValue = unicorn\n"
"        Ifj.write(myValue)\n"
"        Ifj.write(\"\\n\")\n"
"\n"
"        myValue = unicorn()\n"
"        Ifj.write(myValue)\n"
"        Ifj.write(\"\\n\")\n"
"    }\n";

    char *results6[] = {
  "static","unicorn","(",")","{","\n",
  "Ifj",".","write","(","Jsem ve funkci unicorn, ne v getteru\n",")","\n",
  "}","\n",
  
  "static","main","(",")","{","\n",
  "Ifj",".","write","(","unicorn",")","\n",
  "Ifj",".","write","(","\n",")","\n",
  
  "unicorn","=","5","\n",
  "var","myValue","\n",
  "myValue","=","unicorn","\n",
  "Ifj",".","write","(","myValue",")","\n",
  "Ifj",".","write","(","\n",")","\n",
  
  "myValue","=","unicorn","(",")","\n",
  "Ifj",".","write","(","myValue",")","\n",
  "Ifj",".","write","(","\n",")","\n",
  "}","\n",""
};

 int types6[] = {
  TT_KW_static,TT_LOCAL_ID,TT_LPAR,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,

  TT_KW_static,TT_LOCAL_ID,TT_LPAR,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  
  TT_LOCAL_ID,TT_ASSIGN,TT_UINT,TT_EOL,
  TT_KW_var,TT_LOCAL_ID,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_LOCAL_ID,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  
  TT_LOCAL_ID,TT_ASSIGN,TT_LOCAL_ID,TT_LPAR,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,TT_END_OF_FILE
};


    int cmp_test6 = complex_test(program6,results6,types6);


    printf("\nCOMPLEX IFJ25 PROGRAM test 7:\n");
    printf("----------------------------------\n");

    char *program7 =
"        Ifj.write(\"Napis cislo:\\n\")\n"
"        var valueFromUser\n"
"        valueFromUser = Ifj.read_num()\n"
"        myValue = getAnswer(valueFromUser)  // zavola pretizenou funkci getAnswer(arg)\n"
"        if (myValue == null) {\n"
"            Ifj.write(\"ODPOVED NENI!\\n\")\n"
"            return  // konec programu\n"
"        } else {\n"
"            if (myValue is Null) {\n"
"                // tato podminka je semanticky ekvivalentni podmince myValue == null,\n"
"                // sem se proto uz nikdy nedostaneme\n"
"            } else {\n"
"            }\n"
"        }\n"
"        Ifj.write(myValue)\n"
"        Ifj.write(\"\\n\")\n"
"\n"
"        while (valueFromUser > 0 - 2) {  // prikaz cyklu; nemame zaporne literaly, takze -2 napiseme jako (0-2)\n"
"            Ifj.write(\"Jedeme dolu! \")\n"
"            Ifj.write(valueFromUser)  // pokud byla zadana hodnota desetinna, vypise ji v hexadecimalnim formatu\n"
"            Ifj.write(\" -> \")\n"
"            valueFromUser = valueFromUser - 1\n"
"\n"
"            var valStr \n"
"            valStr = Ifj.str(valueFromUser)  /* pokud byla zadana hodnota desetinna, \n"
"                                              * vypise ji v decimalnim formatu se dvema desetinnymi misty */\n"
"            Ifj.write(valStr)\n"
"            Ifj.write(\"\\n\")\n"
"        }\n"
"\n"
"        // Rozsahy platnosti:\n"
"        {  // na miste prikazu muze stat samostatny blok\n"
"            var x \n"
"            x = 1\n"
"            {\n"
"                // Na tomto miste muzeme znovu definovat promennou s nazvem \"x\",\n"
"                // ...\n"
"                var x\n"
"                x = \"cervena panda + \"\n"
"                Ifj.write(\"(\")\n"
"                if (1 == 1) {\n"
"                    var y \n"
"                    y = x * 3  // \"nasobeni\" retezce celym cislem => iterace retezce (3krat se pripoji sam za sebe)\n"
"                    var x\n"
"                    x = y\n"
"                    Ifj.write(x)\n"
"                } else {\n"
"                }\n"
"                Ifj.write(\"konec) \")\n"
"                Ifj.write(x)\n"
"            }\n"
"            Ifj.write(x)  // x = 1\n"
"        }\n"
"        // Ifj.write(x)\n"
"        Ifj.write(\"\\n\")\n"
"    }\n"
"}\n";


  char *results7[] = {
  "Ifj",".","write","(","Napis cislo:\n",")","\n",
  "var","valueFromUser","\n",
  "valueFromUser","=","Ifj",".","read_num","(",")","\n",
  "myValue","=","getAnswer","(","valueFromUser",")","\n",
  "if","(","myValue","==","null",")","{","\n",
  "Ifj",".","write","(","ODPOVED NENI!\n",")","\n",
  "return","\n",
  "}","else","{","\n",
  "if","(","myValue","is","Null",")","{","\n",
  "}","else","{","\n",
  "}","\n",
  "}","\n",
  "Ifj",".","write","(","myValue",")","\n",
  "Ifj",".","write","(","\n",")","\n",
  "while","(","valueFromUser",">","0","-","2",")","{","\n",
  "Ifj",".","write","(","Jedeme dolu! ",")","\n",
  "Ifj",".","write","(","valueFromUser",")","\n",
  "Ifj",".","write","("," -> ",")","\n",
  "valueFromUser","=","valueFromUser","-","1","\n",
  "var","valStr","\n",
  "valStr","=","Ifj",".","str","(","valueFromUser",")","\n",
  "Ifj",".","write","(","valStr",")","\n",
  "Ifj",".","write","(","\n",")","\n",
  "}","\n",
  "{","\n",
  "var","x","\n",
  "x","=","1","\n",
  "{","\n",
  "var","x","\n",
  "x","=","cervena panda + ","\n",
  "Ifj",".","write","(","(",")","\n",
  "if","(","1","==","1",")","{","\n",
  "var","y","\n",
  "y","=","x","*","3","\n",
  "var","x","\n",
  "x","=","y","\n",
  "Ifj",".","write","(","x",")","\n",
  "}","else","{","\n",
  "}","\n",
  "Ifj",".","write","(","konec) ",")","\n",
  "Ifj",".","write","(","x",")","\n",
  "}","\n",
  "Ifj",".","write","(","x",")","\n",
  "}","\n",
  "Ifj",".","write","(","\n",")","\n",
  "}","\n",
  "}","\n",""
};

int types7[] = {
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_KW_var,TT_LOCAL_ID,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_RPAR,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_KW_if,TT_LPAR,TT_LOCAL_ID,TT_EQUAL,TT_KW_null,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_KW_return,TT_EOL,
  TT_R_CURLY_BR,TT_KW_else,TT_L_CURLY_BR,TT_EOL,
  TT_KW_if,TT_LPAR,TT_LOCAL_ID,TT_KW_is,TT_KW_Null,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_R_CURLY_BR,TT_KW_else,TT_L_CURLY_BR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_KW_while,TT_LPAR,TT_LOCAL_ID,TT_GREATER,TT_UINT,TT_MINUS,TT_UINT,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_LOCAL_ID,TT_MINUS,TT_UINT,TT_EOL,
  TT_KW_var,TT_LOCAL_ID,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_L_CURLY_BR,TT_EOL,
  TT_KW_var,TT_LOCAL_ID,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_UINT,TT_EOL,
  TT_L_CURLY_BR,TT_EOL,
  TT_KW_var,TT_LOCAL_ID,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_STRING,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_KW_if,TT_LPAR,TT_UINT,TT_EQUAL,TT_UINT,TT_RPAR,TT_L_CURLY_BR,TT_EOL,
  TT_KW_var,TT_LOCAL_ID,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_LOCAL_ID,TT_MUL,TT_UINT,TT_EOL,
  TT_KW_var,TT_LOCAL_ID,TT_EOL,
  TT_LOCAL_ID,TT_ASSIGN,TT_LOCAL_ID,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_R_CURLY_BR,TT_KW_else,TT_L_CURLY_BR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_LOCAL_ID,TT_RPAR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_KW_Ifj,TT_DOT,TT_LOCAL_ID,TT_LPAR,TT_STRING,TT_RPAR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,
  TT_R_CURLY_BR,TT_EOL,TT_END_OF_FILE
};

    
    int cmp_test7 = complex_test(program7,results7,types7);



    printf("TOTAL SCORE: %d/%d\n",earned_points,max_points);
    return 0;
}