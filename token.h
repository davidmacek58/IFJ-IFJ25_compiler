/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: token.h
*Autori: xmacekd00 (David Macek),
*/

typedef enum{
    TT_LOCAL_ID, //str
    TT_KW_class, //str
    TT_KW_if, //str
    TT_KW_else, //str
    TT_KW_is, //str
    TT_KW_null, //str
    TT_KW_return, //str
    TT_KW_var, //str
    TT_KW_while, //str
    TT_KW_Ifj, //str
    TT_KW_static, //str
    TT_KW_import, //str
    TT_KW_for, //str
    TT_KW_Num, //str
    TT_KW_String, //str
    TT_KW_Null, //str
    TT_GLOBAL_ID, //str
    TT_IFJ_FUNCTION, //str
    TT_UINT, //uint_num
    TT_FLOAT, //double_num
    TT_STRING, //str
    TT_MULTI_LINE_STRING, //str
    TT_PLUS, //single_char
    TT_MINUS, //single_char
    TT_MUL, //single_char
    TT_DIV, //single_char
    TT_LESSER, //single_char
    TT_GREATER, //single_char
    TT_LESSER_EQ, //str
    TT_GREATER_EQ, //str
    TT_EQUAL, //str
    TT_NOT_EQUAL, //str
    TT_ASSTT_IGN, //single_char
    LPAR, //single_char
    TT_RPAR, //single_char
    TT_L_CURLY_BR, //single_char
    TT_R_CURLY_BR,//single_char
    TT_COMMA, //single_char
    TT_DOT, //single_char
    TT_EOL, //single_char
    TT_ONE_LINE_COMMENT, //str
    TT_MULTI_LINE_COMMENT, //str
    TT_END_OF_FILE, //nothing
    TT_INVALID //nothing
}token_type;

typedef struct{
    token_type type;
    union 
    {
        unsigned uint_num;
        double double_num;
        char* str;
        char single_char;
    }attrib;
}token_t;