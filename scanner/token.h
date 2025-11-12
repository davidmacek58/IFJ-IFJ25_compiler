/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: token.h
*Autori: xmacekd00 (David Macek),
*/

#ifndef TOKEN_H
#define TOKEN_H

typedef enum{
    TT_LOCAL_ID, 
    TT_KW_class, 
    TT_KW_if, 
    TT_KW_else, 
    TT_KW_is, 
    TT_KW_null, 
    TT_KW_return, 
    TT_KW_var, 
    TT_KW_while, 
    TT_KW_Ifj, 
    TT_KW_static, 
    TT_KW_import, 
    TT_KW_for, 
    TT_KW_Num, 
    TT_KW_String, 
    TT_KW_Null, 
    TT_KW_TRUE,
    TT_KW_FALSE,
    TT_KW_Bool,
    TT_GLOBAL_ID, 
    TT_IFJ_FUNCTION, 
    TT_UINT, 
    TT_FLOAT, 
    TT_STRING, 
    TT_MULTI_LINE_STRING, 
    TT_PLUS, 
    TT_MINUS, 
    TT_MUL, 
    TT_DIV, 
    TT_LESSER, 
    TT_GREATER, 
    TT_LESSER_EQ, 
    TT_GREATER_EQ, 
    TT_EQUAL, 
    TT_NOT_EQUAL, 
    TT_ASSIGN, 
    TT_LPAR, 
    TT_RPAR, 
    TT_L_CURLY_BR, 
    TT_R_CURLY_BR,
    TT_COMMA, 
    TT_DOT, 
    TT_EOL, 
    TT_END_OF_FILE, 
    TT_INVALID,
    TT_AND,
    TT_OR,
    TT_NOT,
    TT_HEX_UINT
}token_type;

typedef struct{
    char* str;
    unsigned free_index;
    unsigned max_index;
}raw_token;

typedef struct{
    token_type type;
    raw_token* rt;
}token_t;

typedef struct{
    char *str;
    token_type type;
}kw;

#endif // TOKEN_H