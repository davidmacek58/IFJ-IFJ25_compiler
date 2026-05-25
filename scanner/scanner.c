/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: scanner.c
*Autori: xmacekd00 (David Macek),
*/
#include "scanner.h"
#include <string.h>

//done
reader* reader_init(FILE* in)
{
    reader* r = (reader*)malloc(sizeof(reader));
    if(!r) {fprintf(stderr,"Compiler error (scanner), reader init failed\n");return NULL;}

    r->in=in;
    r->has_next_char=0;
    r->next_char=0;

    return r;
}

int rgetc(reader* r)
{
    if(r->has_next_char)
    {
        r->has_next_char=0;
        return r->next_char;
    }
    else return fgetc(r->in);
}

int rungetc(reader* r,int c)
{
    if(!r) {fprintf(stderr,"Compiler error (scanner), reader not initialized\n");return 99;}
    if(r->has_next_char==1)
    {
        ungetc(r->next_char,r->in);
        r->next_char=c;
    }
    else
    {
        r->has_next_char=1;
        r->next_char=c;
    }
    
    return 0;
}

void reader_dispose(reader* r)
{
    if(!r) return;

    r->in=NULL;
    r->has_next_char=0;
    r->next_char=0;
    free(r);
    r=NULL;
}

raw_token* raw_token_init()
{
    raw_token* rt = (raw_token*)malloc(sizeof(raw_token));
    if(!rt) {fprintf(stderr,"Compiler error (scanner), allocation of raw token failed\n");return NULL;}

    rt->free_index=0;
    rt->max_index=0;
    rt->str=(char*)malloc(2*sizeof(char));
    if(!rt->str)
    {
        free(rt);
        fprintf(stderr,"Compiler error (scanner), raw token string allocation failed\n");
        return NULL;
    }
    else
    {
        rt->str[0]='\0';
        return rt;
    } 
}

void raw_token_dispose(raw_token* rt)
{
    if(!rt) return;
    
    free(rt->str);
    rt->str=NULL;
    rt->free_index=0;
    rt->max_index=0;
    free(rt);
}

int raw_token_addchar(raw_token* rt, char c)
{
    if(!rt || !rt->str) {fprintf(stderr,"Compiler error (scanner), raw token invalid pointer\n");return 99;}

    //check if bigger capacity is needed
    if(rt->free_index==rt->max_index+1)
    {
        unsigned new_size = (rt->max_index+2)*2;
        char* new_arr = (char*)realloc(rt->str,new_size);
        if(!new_arr) {fprintf(stderr,"Compiler error (scanner), doubling memory of raw token failed\n");return 99;}

        rt->str=new_arr;
        rt->max_index=new_size-2;
    }

    //add item and /0 to string
    rt->str[rt->free_index]=c;
    rt->str[rt->free_index+1]='\0';
    (rt->free_index)++;

    return 0;
}

int raw_token_remove_last(raw_token* rt)
{
    if(!rt || !rt->str) {fprintf(stderr,"Compiler error (scanner), raw token not initialized\n");return 99;}
    if(rt->free_index==0) {fprintf(stderr,"Compiler error (scanner), raw token negative index\n");return 99;}
    rt->str[rt->free_index-1]='\0';
    (rt->free_index)--;

    return 0;
}

char_type get_char_type(char c)
{
    if(c=='0') return CT_ZERO;
    else if(c>='1' && c<='9') return CT_NON_ZERO_NUM;
    else if(c=='I') return CT_LETTER_I;
    else if((c>='a' && c<='z') || (c>='A' && c<='Z')) return CT_NON_I_LETTER;
    else if(c=='_') return CT_UNDERSCORE;
    else if(c=='"') return CT_DOUBLE_QUOTE;
    else if(c=='=') return CT_EQ_SIGN;
    else if(c=='!') return CT_EXCL_MARK;
    else if(c=='&') return CT_AND;
    else if(c=='|') return CT_OR;
    else if(c=='<') return CT_LESSER;
    else if(c=='>') return CT_GREATER;
    else if(c=='+' || c=='-' || c=='*' || c=='(' || c==')' || c=='\n' ||
            c=='{' || c=='}' || c==',' || c=='.') return CT_OTHER_SPECIAL_CHARS;
    else return CT_INVALID_CHAR;
}

int not_state(token_t* token,reader* reader)
{
    if(!token) {fprintf(stderr,"Compiler error (scanner), token not initialized\n");return 99;}

    int err_code=raw_token_addchar(token->rt,'!');
    if(err_code) return err_code;

    int c = rgetc(reader);

    //check if next char is '=', which means valid 'not equal' operator
    if(c=='=')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        token->type=TT_NOT_EQUAL;
        return 0;
    }
    //invalid 'not equal' operator, push back char and return invalid token
    else
    {
        token->type=TT_NOT;
        rungetc(reader,c);
        return 0;
    }
    fprintf(stderr,"Compiler error (scanner), unexpected state in not_state\n");
    return 99;
}

int lesser_state(token_t* token, reader* reader)
{
    if(!token || !reader) {fprintf(stderr,"Compiler error (scanner), reader or token not initialized\n");return 99;}

    int err_code=raw_token_addchar(token->rt,'<');
    if(err_code) return err_code;

    int c = rgetc(reader);

    //check if next char is '=', which means LoE operator
    if(c=='=')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        token->type=TT_LESSER_EQ;
        return 0;
    }
    //valid lesser operator, push back char and set token type to greater
    else
    {
        rungetc(reader,c);
        token->type=TT_LESSER;
        return 0;
    }
    fprintf(stderr,"Compiler error (scanner), unexpected state in lesser_state\n");
    return 99;
}

int greater_state(token_t* token, reader*reader)
{
    if(!token || !reader) { fprintf(stderr,"Compiler error (scanner), reader or token not initialized\n");return 99;}

    int err_code=raw_token_addchar(token->rt,'>');
    if(err_code) return err_code;

    int c = rgetc(reader);

    //check if next char is '=', which means GoE operator
    if(c=='=')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        token->type=TT_GREATER_EQ;
        return 0;
    }
    //valid greater operator, push back char and set token type to greater
    else
    {
        rungetc(reader,c);
        token->type=TT_GREATER;
        return 0;
    }
    fprintf(stderr,"Compiler error (scanner), unexpected state in greater_state\n");
    return 99;
}

int is_equal_state(token_t* token)
{
    //null pointer check
    if(!token || !token->rt ) {fprintf(stderr,"Compiler error (scanner), token not initialized\n");return 99;}
    
    //add character '=' to the raw token string 
    int err_code=raw_token_addchar(token->rt,'=');
    if(err_code) return err_code;
    token->type=TT_EQUAL;
    return 0;
}

int assignment_state(token_t* token,reader* reader)
{
    if(!token || !reader) {fprintf(stderr,"Compiler error (scanner), token or reader not initialized\n");return 99;}

    //add '=' character to the raw token string
    int err_code=raw_token_addchar(token->rt,'=');
    if(err_code) return err_code;

    int c = rgetc(reader);
    //check if next character is '='
    if(c == '=')
    {
        int err_code= is_equal_state(token);
        return err_code;
    }
    else
    {
        //push back the character and set token->type= asignment
        rungetc(reader,c);
        token->type=TT_ASSIGN;
        return 0;
    }
}

int special_char_state(token_t* token, char current_char)
{
    if(!token) {fprintf(stderr,"Compiler error (scanner), token not initialized\n");return 99;}
    int err_code = raw_token_addchar(token->rt,current_char);
    if(err_code) return err_code;

    switch(current_char)
    {
        case'+':
            token->type=TT_PLUS;
            return 0;
        case'-':
            token->type=TT_MINUS;
            return 0;
        case'*':
            token->type=TT_MUL;
            return 0;
        case')':
            token->type=TT_RPAR;
            return 0;
        case'(':
            token->type=TT_LPAR;
            return 0;
        case'{':
            token->type=TT_L_CURLY_BR;
            return 0;
        case'}':
            token->type=TT_R_CURLY_BR;
            return 0;
        case',':
            token->type=TT_COMMA;
            return 0;
        case'.':
            token->type=TT_DOT;
            return 0;
        case '\n':
            token->type=TT_EOL;
            return 0;
        default:
            token->type=TT_INVALID;
            fprintf(stderr,"Compiler error (scanner), invalid character in special_char_state\n");
            return 99;
    }
    fprintf(stderr,"Compiler error (scanner), switch did not end correctly in special_char_state\n");
    return 99;
}

int single_line_comment_state(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}
    
    int c = rgetc(reader);
    //skip all characters of comment till \n or EOF
    while(c!='\n' && c!=EOF)
    {
        c=rgetc(reader);
    }
    c=rgetc(reader);
    while(c=='\n')
    {
        c=rgetc(reader);
    }
    rungetc(reader,c);
    token->type=TT_EOL;
    return 0;
}

int multi_line_comment_state(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}

    int counter =1;
    //loop till multi line comment closing or EOF
    while(counter>0)
    {
        int c = rgetc(reader);
        //check for multi line comment closing
        if(c=='*')
        {
            c=rgetc(reader);
            if(c=='/') counter--;
        }
        //check for multi line comment opening
        else if(c=='/')
        {
            c=rgetc(reader);
            if(c=='*') counter++;
        }
        //check EOF
        else if(c==EOF)
        {
            token->type=TT_INVALID;
            fprintf(stderr,"Lexical error, unclosed multi-line comment\n");
            return 1;
        }
    }
    token->type=TT_EOL;
    return 0;
}

int slash_state(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized");return 99;}
    int err_code=0;
    int c = rgetc(reader);
    //if next character is not '/' or '*', token is division operator
    if(c!='/' && c!='*')
    {
        //add '/' to the raw token
        err_code=raw_token_addchar(token->rt,'/');
        if(err_code) return err_code;
        token->type=TT_DIV;
        rungetc(reader,c);
        return 0;
    }
    //single line comment
    else if(c=='/')
    {
        err_code=single_line_comment_state(token,reader);
        return err_code;
    }
    //multi line comment
    else if(c=='*')
    {
        err_code=multi_line_comment_state(token,reader);
        return err_code;
    }
    {fprintf(stderr, "Compiler error (scanner), unexpected behavior of slash state\n");return 99;}
}

int hex_byte_to_int(char c)  
{
    switch(c)
    {
        case '0':
            return 0;
        case '1':
            return 1;
        case '2':
            return 2;
        case '3':
            return 3;
        case '4':
            return 4;
        case '5':
            return 5;
        case '6':
            return 6;
        case '7':
            return 7;
        case '8':
            return 8;
        case '9':
            return 9;
        case 'a':
            return 10;
        case 'b':
            return 11;
        case 'c':
            return 12;
        case 'd':
            return 13;
        case 'e':
            return 14;
        case 'f':
            return 15;
        case 'A':
            return 10;
        case 'B':
            return 11;
        case 'C': 
            return 12;
        case 'D':
            return 13;
        case 'E':
            return 14;
        case 'F':
            return 15;
    }
    return 99;
}

int add_hex_char(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt->str || !token->rt) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}
    int err_code=0;
    int c = rgetc(reader);
    int ascii_val=0;
    //valid hex char check
    if((c>='0' && c<='9') || (c>='a' && c<='f') || (c>='A' && c<='F'))
    {
        //first hex digit to int
        ascii_val+=hex_byte_to_int((char)c)*16;
        c=rgetc(reader);
        //second hex digit validity check
        if((c>='0' && c<='9') || (c>='a' && c<='f') || (c>='A' && c<='F'))
        {
            ascii_val+=hex_byte_to_int((char)c);
            err_code=raw_token_addchar(token->rt,(char)ascii_val);
            if(err_code) return err_code;
            return 0;
        }
        else
        {
            fprintf(stderr,"Lexical error, unexpected hex characted: %c, (expected-a-f/A-F/0-9)\n",c);
            rungetc(reader,c);
            return 1;
        }
    }
    else
    {
        fprintf(stderr,"Lexical error, unexpected hex characted: %c, (expected-a-f/A-F/0-9)\n",c);
        rungetc(reader,c);
        return 1;
    }
}

int add_escape_char(token_t* token, reader* reader)
{
    int err_code=0;
    int c= rgetc(reader);
    switch(c)
    {
        case '"':
            err_code=raw_token_addchar(token->rt,'"');
            if(err_code) return err_code;
            break;

        case '\\':
            err_code=raw_token_addchar(token->rt,'\\');
            if(err_code) return err_code;
            break;

        case 'n':
            err_code=raw_token_addchar(token->rt,'\n');
            if(err_code) return err_code;
            break;

        case 't':
            err_code=raw_token_addchar(token->rt,'\t');
            if(err_code) return err_code;
            break;

        case 'r':
            err_code=raw_token_addchar(token->rt,'\r');
            if(err_code) return err_code;
            break;

        case 'x':
            err_code=add_hex_char(token,reader);
            if(err_code) return err_code;
            break;

        default:
            fprintf(stderr,"Lexical error, unexpected character in escape sequence: %c,(expected-\\/\"/n/t/r/x)\n",c);
            rungetc(reader,c);
            return 1;
    }
    return 0;
}

int single_line_string_state(token_t* token, reader* reader, int c)
{
    if(!token || !reader || !token->rt || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}

    int err_code=0;
    while(c!='"')
    {
        //character is valid non-escape character
        if(c!='"' && c!='\\' && c>31 && c<127)
        {
            err_code=raw_token_addchar(token->rt,(char)c);
            if(err_code) return err_code;
        }
        //escape sequence
        else if(c=='\\')
        {
            err_code=add_escape_char(token,reader);
            if(err_code) return err_code;  
        }
        else
        {
            fprintf(stderr,"Lexical error, unexpected character in string: %c\n",c);
            rungetc(reader,c);
            token->type=TT_INVALID;
            return 1;
        }
        c=rgetc(reader);
    }
    token->type=TT_STRING;
    return 0;
}

int rm_last_white_space_line(token_t* token)
{
    if(!token || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), token not initialized\n");return 99;}
    int new_free_index = token->rt->free_index-1;

    if(new_free_index>=0 && token->rt->str[new_free_index]=='\n')
    {
        token->rt->str[new_free_index]='\0';
        token->rt->free_index=new_free_index;
        return 0;
    }

    //remove spaces, tabs and \n after last /n
    while(new_free_index>=0 && (token->rt->str[new_free_index]==' ' || token->rt->str[new_free_index]=='\t'))
    {
        new_free_index--;
        if(token->rt->str[new_free_index]!=' ' && token->rt->str[new_free_index] != '\t'
         && token->rt->str[new_free_index]!='\n')
        {
            return 0;
        }
        else if(token->rt->str[new_free_index]=='\n')
        {
            token->rt->str[new_free_index]='\0';
            token->rt->free_index=new_free_index;
            return 0;
        }
    }
    return 0;
}

int rm_white_space_start(token_t* token, reader* reader)
{
    if(!token || !reader) {fprintf(stderr,"Compiler error (scanner), reader or token not initialized\n");return 99;}
    //new_rt is a temp buffer for storing the string with all characters
    raw_token* new_rt = raw_token_init();
    if(!new_rt || !new_rt->str) {fprintf(stderr,"Compiler error (scanner), alloc of new raw token in rm_white_space_start failed\n");return 99;}

    int err_code=0;

    int c = rgetc(reader);
    //add all white spaces to the new_rt
    while(c==' ' || c=='\t')
    {
        err_code=raw_token_addchar(new_rt,(char)c);
        if(err_code) 
        {
            raw_token_dispose(new_rt);
            return err_code;
        }
        c=rgetc(reader);
    }
    //if the first character after white spaces is \n, then throw the white spaces away
    if(c=='\n')
    {
        raw_token_dispose(new_rt);
        return 0;
    }
    //if the first character after white spaces is not \n, then continue with new_rt
    else
    {
        rungetc(reader,c);
        raw_token_dispose(token->rt);
        token->rt=new_rt;
        return 0;
    }

}

int multi_line_string_state(token_t* token, reader* reader)
{   
    if(!token || !reader || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}
    //remove white spaces from the start of the string
    
    int err_code = rm_white_space_start(token,reader);
    if(err_code) return err_code;

    int c = rgetc(reader);
    int quotes_in_a_row=0;
    //loop till 3 double quotes in a row
    while(quotes_in_a_row<3)
    {
        if(c=='"')
        {
            quotes_in_a_row++;
            err_code=raw_token_addchar(token->rt,'"');
            if(err_code) return err_code;
        }
        else if(c=='\t'|| c=='\n' || (c>=32 && c<'"') || (c>'"' && c<=126))
        {
            quotes_in_a_row=0;   
            err_code=raw_token_addchar(token->rt,c);
            if(err_code) return err_code;
        }
        else
        {
            fprintf(stderr,"Lexical error, unexpected character in multi-line string: %c\n",c);
            rungetc(reader,c);
            token->type=TT_INVALID;
            return 1;
        }
        c=rgetc(reader);
    }
    rungetc(reader,c);
    //remove last 3 '"' characters from the string
    for(int i=0;i<3;i++) err_code=raw_token_remove_last(token->rt);
    if(err_code) return err_code;
    //post process string
    err_code=rm_last_white_space_line(token);
    token->type=TT_MULTI_LINE_STRING;
    return err_code;
}

int double_q_state(token_t* token, reader* reader)
{
    int err_code=0;

    if(!token || !reader || !token->rt) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}

    int c = rgetc(reader);
    //first letter of string
    if(c!='"')
    {
        err_code=single_line_string_state(token,reader,c);
        return err_code;
    }

    c = rgetc(reader);
    //multi line string
    if(c=='"')
    {
        err_code=multi_line_string_state(token,reader);
        return err_code;
    }
    //empty string
    else
    {
        rungetc(reader,c);
        token->type=TT_STRING;
        return 0;
    }
}

int id_final_state(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}
    //add characters to token string till non valid char is found
    int err_code=0;
    int c= rgetc(reader);
    while((c>='a' && c<='z' )|| (c>='A' && c<='Z') || (c>='0' && c<='9') || (c=='_'))
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        c=rgetc(reader);
    }
    rungetc(reader,c);
    err_code=kw_check(token);
    return err_code;
}

int underscore_state(token_t* token,reader* reader)
{
    if(!token || !reader || !token->rt) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}

    //add '_' character to token string
    int err_code=raw_token_addchar(token->rt,'_');
    if(err_code) return err_code;

    int c = rgetc(reader);
    //check if next char is '_' (path to valid global id)
    if(c=='_')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;

        c= rgetc(reader);
        //check if the next character is allowed in global id
        if((c>='a' && c<='z') || (c>='A' && c<='Z' )|| (c>='0' && c<='9') || c=='_')
        {
            err_code = raw_token_addchar(token->rt,c);
            if(err_code) return err_code;
            token->type=TT_GLOBAL_ID;
           
            err_code=id_final_state(token,reader);
            return err_code;
            
        }
        else
        {
            rungetc(reader,c);
            token->type=TT_INVALID;
            fprintf(stderr,"Lexical error, unexpected character after __, (expected-a-z/A-Z/0-9/_)\n");
            return 1;
        }
    }
    else
    {
        rungetc(reader,c);
        token->type=TT_INVALID;
        fprintf(stderr,"Lexical error, unexpected character after _ (expected-_)\n");
        return 1;
    }
}

int non_letter_I_state(token_t* token, reader* reader, char c)
{
    if(!token || !reader || !token->rt) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}

    //add first letter to the local id string
    int err_code=raw_token_addchar(token->rt,c);
    if(err_code) return err_code;
    token->type=TT_LOCAL_ID;
    err_code=id_final_state(token,reader);
    return err_code;
}

int letter_I_state(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt) {fprintf(stderr,"Compiler error (scanner), reader/toke/raw token not initialized\n");return 99;}

    //add 'I' to the raw token string
    int err_code=raw_token_addchar(token->rt,'I');
    if(err_code) return err_code;

    int c = rgetc(reader);
    //if next letter is not 'f', token is local id
    if(c!='f')
    {
        rungetc(reader,c);
        token->type=TT_LOCAL_ID;
        err_code=id_final_state(token,reader);
        return err_code;
    }

    //add 'f' to the raw token string
    err_code=raw_token_addchar(token->rt,'f');
    if(err_code) return err_code;

    c=rgetc(reader);
    //if next letter is not 'j', token is local id
    if(c!='j')
    {
        rungetc(reader,c);
        token->type=TT_LOCAL_ID;
        err_code=id_final_state(token,reader);
        return err_code;
    }

    //add 'j' to the raw token string
    err_code=raw_token_addchar(token->rt,'j');
    if(err_code) return err_code;

    c=rgetc(reader);
    
    if(!((c>='a' && c<='z' )|| (c>='A' && c<='Z') || (c>='0' && c<='9') || (c=='_')))
    {
        rungetc(reader,c);
        token->type=TT_KW_Ifj;
        return 0;
    }
    else
    {
        rungetc(reader,c);
        token->type=TT_LOCAL_ID;
        err_code=id_final_state(token,reader);
        return err_code;
    }
}

int add_exponent_digits(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}
    
    int err_code=raw_token_addchar(token->rt,'e');
    if(err_code) return err_code;

    int c = rgetc(reader);
    if(c=='+' || c=='-')
    {
        err_code=raw_token_addchar(token->rt,(char)c);
        if(err_code) return err_code;    
        c=rgetc(reader);
        if(c<'0' || c>'9')
        {
            fprintf(stderr,"Lexical error, first character after sign in exponent has to be a number\n");
            return 1;
        }
    }
    else if(c<'0' || c>'9')
    {
        rungetc(reader,c);
        token->type=TT_INVALID;
        fprintf(stderr,"Lexical error, first character after exponent must be a number or a sign\n");
        return 1;
    }

    
    while(c>='0' && c<='9')
    {
        err_code=raw_token_addchar(token->rt,(char)c);
        if(err_code)return err_code;
        c=rgetc(reader);
    }

    rungetc(reader,c);
    token->type=TT_FLOAT;
    return 0;
}

int add_floating_point_digits(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}

    int err_code=raw_token_addchar(token->rt,'.');
    if(err_code) return err_code;

    int c = rgetc(reader);
    //first char after '.' must be a digit
    if(c<'0' || c>'9')
    {
        rungetc(reader,c);
        token->type=TT_INVALID;
        fprintf(stderr,"Lexical error, first character after decimal point must be a number\n");
        return 1;
    }
    
    while(c>='0' && c<='9')
    {
        err_code=raw_token_addchar(token->rt,(char)c);
        if(err_code) return err_code;
        c=rgetc(reader);
    }

    if(c=='e' || c=='E')
    {   
        err_code=add_exponent_digits(token,reader);
        return err_code;
    }
    else
    {
        rungetc(reader,c);
        token->type=TT_FLOAT;
        return 0;
    }

}

int non_zero_num_state(token_t* token, reader* reader, int* current_char)
{
    if(!token || !reader || !token->rt || !token->rt->str || !current_char) {fprintf(stderr,"Compiler error (scanner),reader/token/raw token not initialized\n");return 99;}
    //add digit to raw token
    int err_code=raw_token_addchar(token->rt,(char)(*current_char));
    if(err_code) return err_code;

    int c=rgetc(reader);
    //add digits to the raw token
    while(c>='0' && c<='9')
    {
        err_code=raw_token_addchar(token->rt,(char)c);
        if(err_code) return err_code;
        c=rgetc(reader);
    }

    if(c=='e' || c=='E')
    {
        err_code=add_exponent_digits(token,reader);
        return err_code;
    }
    else if(c=='.')
    {
        err_code=add_floating_point_digits(token,reader);
        return err_code;
    }
    else
    {
        rungetc(reader,c);
        token->type=TT_UINT;
        return 0;
    }
}

int add_hex_uint(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}
    int err_code=0;
    int c = rgetc(reader);
    //first char after 0x must be valid hex char
    if((c>='0' && c<='9') || (c>='a' && c<='f') || (c>='A' && c<='F'))
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
    }
    //invalid hex number 
    else
    {
        rungetc(reader,c);
        token->type=TT_INVALID;
        fprintf(stderr,"Lexical error, invalid hex character\n");
        return 1;
    }
    c=rgetc(reader);
    while((c>='0' && c<='9') || (c>='a' && c<='f') || (c>='A' && c<='F'))
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        c=rgetc(reader);
    }
    rungetc(reader,c);
    token->type=TT_HEX_UINT;
    return 0;
}

int zero_num_state(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt || !token->rt->str) {fprintf(stderr,"Compiler error (scnaner), reader/token/raw token not initialized\n");return 99;}

    int err_code=raw_token_addchar(token->rt,'0');
    if(err_code) return err_code;

    int c = rgetc(reader);
    if(c=='.')
    {
        err_code=add_floating_point_digits(token,reader);
        return err_code;
    }
    else if (c=='e' || c=='E')
    {
        err_code=add_exponent_digits(token,reader);
        return err_code;
    }
    else if(c=='x')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        err_code=add_hex_uint(token,reader);
        return err_code;
    }
    else if(c>='0' && c<='9')
    {
        rungetc(reader,c);
        token->type=TT_INVALID;
        fprintf(stderr,"Lexical error, invalid character after char 0 (expected-./e/E/x)\n");
        return 1;
    }
    else
    {
        rungetc(reader,c);
        token->type=TT_UINT;
        return 0;
    }
}

int and_state(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}

    int err_code = raw_token_addchar(token->rt,'&');
    if(err_code) return err_code;

    int c = rgetc(reader);
    if(c=='&')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        token->type=TT_AND;
        return 0;
    }
    else
    {
        rungetc(reader,c);
        token->type=TT_INVALID;
        fprintf(stderr,"Lexical error, after & unexpected character (expected-&)\n");
        return 1;
    }
    fprintf(stderr,"Compiler error (scanner), unexpected character in and state\n");
    return 99;
}

int or_state(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/tokne/raw token not initialized \n");return 99;}

    int err_code = raw_token_addchar(token->rt,'|');
    if(err_code) return err_code;

    int c = rgetc(reader);
    if(c=='|')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        token->type=TT_OR;
        return 0;
    }
    else
    {
        rungetc(reader,c);
        token->type=TT_INVALID;
        fprintf(stderr,"Lexical error, after | unexpected character(expected-|)\n");
        return 1;
    }
    fprintf(stderr,"Compiler error (scanner), unexpected character in or state\n");
    return 99;
}

int skip_white_spaces(token_t* token, reader* reader, int  current_char)
{
    if(!token || !reader || !token->rt || !token->rt->str ) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialized\n");return 99;}
    if(current_char!=' ' && current_char!='\t' && current_char!='\n') return 0;

    while(current_char==' ' || current_char=='\t' || current_char=='\n')
    {
        if(current_char=='\n')
        {
            token->type=TT_EOL;
        }
        current_char=rgetc(reader);
    }
    rungetc(reader,current_char);                                       //tadyyyy
    return 20;
}

int skip_comments(token_t* token, reader* reader, int* current_char)
{
    if(!token || !reader || !token->rt || !token->rt->str) {fprintf(stderr,"Compiler error (scanner), reader/token/raw token not initialiezd\n");return 99;}
    if(*current_char=='/')
    {
        int err_code=slash_state(token,reader);
        if(err_code) return err_code;
        else return 20;
    } 
    return 0;
}

int kw_check(token_t *token)
{
    kw kw_table[]={{"class",TT_KW_class},{"if",TT_KW_if},{"else",TT_KW_else},{"is",TT_KW_is},{"null",TT_KW_null},
                    {"return",TT_KW_return},{"var",TT_KW_var},{"while",TT_KW_while},{"Ifj",TT_KW_Ifj},{"static",TT_KW_static},{"import",TT_KW_import},
                    {"for",TT_KW_for},{"Num",TT_KW_Num},{"String",TT_KW_String},{"Null",TT_KW_Null},{"true",TT_KW_TRUE},{"false",TT_KW_FALSE},{"Bool",TT_KW_Bool}};
    int kw_table_len = 17;

    if(token->type!=TT_LOCAL_ID) return 0;

    for(int i =0;i<kw_table_len;i++)
    {
        char* kw = kw_table[i].str;

        if(strcmp(kw,token->rt->str)==0)
        {
            token->type = kw_table[i].type;
            return 0;
        }
    }
    return 0;
}

int start_state(token_t* token, reader* reader, int current_char)
{
    char_type current_char_type = get_char_type((char)current_char);
    int err_code=0;

    switch(current_char_type)
    {
        case (CT_AND):
            err_code=and_state(token,reader);
            break; 

        case (CT_OR):
            err_code=or_state(token,reader);
            break; 

        case(CT_ZERO):
            err_code=zero_num_state(token,reader);
            break; 

        case(CT_NON_ZERO_NUM):
            err_code=non_zero_num_state(token,reader, &current_char);
            break; 

        case(CT_LETTER_I):
            err_code=letter_I_state(token,reader);
            break;

        case(CT_NON_I_LETTER):
            err_code=non_letter_I_state(token,reader,(char)current_char);
            break;

        case(CT_UNDERSCORE):
            err_code=underscore_state(token,reader);
            break;

        case(CT_DOUBLE_QUOTE):
            err_code=double_q_state(token,reader);
            break;

        case(CT_OTHER_SPECIAL_CHARS):
            err_code=special_char_state(token,(char)current_char);
            break;

        case(CT_EQ_SIGN):
            err_code=assignment_state(token,reader);
            break;

        case(CT_EXCL_MARK):
            err_code=not_state(token,reader);
            break;

        case(CT_GREATER):
            err_code=greater_state(token,reader);
            break;

        case(CT_LESSER):
            err_code=lesser_state(token,reader);
            break;

        case(CT_INVALID_CHAR):
            fprintf(stderr,"Lexical error, invalid char with ascii value: %d\n",current_char);
            err_code=1;
            break;

        default:
            err_code=99;
            break;
    }
    return err_code;
}

int get_token(token_t* token, reader* reader)
{   if(!token || !reader) {fprintf(stderr,"Compiler error (scanner), reader or token not initialized\n");return 99;}
    token->rt=raw_token_init();
    if(!token->rt) {fprintf(stderr,"Compiler error (scanner), raw token not initialized\n");return 99;}

    token->type=TT_INVALID;

    int err_code=0;
    int current_char = rgetc(reader);

    //skip all white spaces and comments, return if char is EOF
    while(current_char==' ' || current_char=='\t' || current_char=='/' || current_char==EOF || current_char== '\n')
    {
        //first char in token is end of file
        if(current_char== EOF)
        {
            //return EOL before EOF
            if(token->type==TT_EOL)
            {
                int err_code=raw_token_addchar(token->rt,'\n');
                return err_code;
            } 

            token->type=TT_END_OF_FILE;
            return 0;
        }

        //skip all white spaces (' ', '\t')
        err_code=skip_white_spaces(token,reader,current_char);
        if(err_code==20)current_char=rgetc(reader);
        else if(err_code) return err_code;
        //skip comments
        err_code=skip_comments(token,reader,&current_char);
        if(err_code)
        {
            if(err_code!=20) return err_code;
            else current_char=rgetc(reader);
        }
        
        if(token->type==TT_DIV) return 0;
        //current_char=rgetc(reader);
    }
    if(token->type==TT_EOL)
    {
        rungetc(reader,current_char);
        int err_code=raw_token_addchar(token->rt,'\n');
        return err_code;
    }
    
    err_code=start_state(token,reader,current_char);

    if(err_code)
    {
        token->type=TT_INVALID;
        raw_token_dispose(token->rt);
        token->rt=NULL;
    }
    return err_code;
}