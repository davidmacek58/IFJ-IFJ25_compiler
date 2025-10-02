/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: scanner.c
*Autori: xmacekd00 (David Macek),
*/
#include "scanner.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct{
    char* str;
    unsigned capacity;
    unsigned max_capacity;
}raw_token;

raw_token *raw_token_init()
{
    raw_token rt;
    rt.capacity=1;
    rt.max_capacity=1;
    rt.str=(char*)malloc(2*sizeof(char));
    if(rt.str==NULL) return NULL;
}

void raw_token_dispose(raw_token* rt)
{
    free(rt->str);
    rt->str=NULL;
    rt->capacity=0;
    rt->max_capacity=0;
}
//todo podle potreby
void raw_token_addchar(raw_token* rt, char ch)
{
    if(rt->capacity>1)
    {

    }
    else if(rt->capacity==1)
    {

    }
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
    else if(c=='/') return CT_SLASH;
    else if(c=='+' || c=='-' || c=='*' || c=='(' || c==')' || c=='EOL' ||
            c=='{' || c=='}' || c==',' || c=='.', c=='<' || c=='>') return CT_OTHER_SPECIAL_CHARS;
    else return CT_INVALID_CHAR;
}


void not_state(token_t* token, char * token_char)
{

}

void lesser_state(token_t* token, char* token_char)
{

}

void greater_state(token_t* token, char* token_char)
{

}

void equal_state(token_t* token, char* token_char)
{

}

void special_char_state(token_t* token, char token_char)
{
    token->attrib.single_char=token_char;

    switch(token_char)
    {
        case'+':
            token->type=TT_PLUS;
            break;
        case'-':
            token->type=TT_MINUS;
            break;
        case'*':
            token->type=TT_MUL;
            break;
        case')':
            token->type=TT_RPAR;
            break;
        case'(':
            token->type=LPAR;
            break;
        case'{':
            token->type=TT_L_CURLY_BR;
            break;
        case'}':
            token->type=TT_R_CURLY_BR;
            break;
        case',':
            token->type=TT_COMMA;
            break;
        case'.':
            token->type=TT_DOT;
            break;
        case 'EOL':
            token->type=TT_EOL;
            break;
        default:
            token->type=TT_INVALID;
            break;
    }
}

void slash_state(token_t* token, char* token_char)
{

}

void double_q_state(token_t* token, char* token_char)
{

}

void underscore_state(token_t* token, char* token_char)
{

}

void non_letter_I_state(token_t* token, char* token_char)
{

}

void letter_I_state(token_t* token, char* token_char)
{

}

void non_zero_num_state(token_t* token, char* token_char)
{

}

void zero_num_state(token_t* token, char* token_char)
{

}


//initial state of finite state machine
token_t get_token()
{   
    token_t token;
    token.type=TT_INVALID;

    char token_char = getc(stdin);

    //first token character is end of file
    if(token_char== EOF)
    {
        token.type=TT_END_OF_FILE;
        return token;
    }
    //first token character is a tab or space
    if(token_char==' ' || token_char=='\t')
    {
        //skip all tabs or spaces infront of a token
        do
        {
            token_char=getc(stdin);
        } while (token_char == ' ' || token_char=='\n');
    }

    char_type token_char_type = get_char_type(token_char);

    switch(token_char_type)
    {
        case(CT_ZERO):
            zero_num_state(&token,&token_char);
        case(CT_NON_ZERO_NUM):
            non_zero_num_state(&token,&token_char);
        case(CT_LETTER_I):
            letter_I_state(&token,&token_char);
        case(CT_NON_I_LETTER):
            non_letter_I_state(&token,&token_char);
        case(CT_UNDERSCORE):
            underscore_state(&token,&token_char);
        case(CT_DOUBLE_QUOTE):
            double_q_state(&token,&token_char);
        case(CT_SLASH):
            slash_state(&token,&token_char);
        case(CT_OTHER_SPECIAL_CHARS):
            special_char_state(&token,token_char);
            break;
        case(CT_EQ_SIGN):
            equal_state(&token,&token_char);
        case(CT_EXCL_MARK):
            not_state(&token, &token_char);
        case(CT_GREATER):
            greater_state(&token,&token_char);
        case(CT_LESSER):
            lesser_state(&token,&token_char);
        case(CT_INVALID_CHAR):
            token.type=TT_INVALID;
            return token;
        default:
            token.type=TT_INVALID;
            return token;
    }


    return token;
}