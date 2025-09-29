/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: scanner.c
*Autori: xmacekd00 (David Macek),
*/

typedef enum{
    LOCAL_ID,
    KW_class,
    KW_if,
    KW_else,
    KW_is,
    KW_null,
    KW_return,
    KW_var,
    KW_while,
    KW_Ifj,
    KW_static,
    KW_import,
    KW_for,
    KW_Num,
    KW_String,
    KW_Null,
    GLOBAL_ID,
    IFJ_FUNCTION,
    UINT,
    FLOAT,
    STRING,
    MULTI_LINE_STRING,
    PLUS,
    MINUS,
    MUL,
    DIV,
    LESSER,
    GREATER,
    LESSER_EQ,
    GREATER_EQ,
    EQUAL,
    NOT_EQUAL,
    ASSIGN,
    LPAR,
    RPAR,
    L_CURLY_BR,
    R_CURLY_BR,
    COMMA,
    DOT,
    EOL,
    ONE_LINE_COMMENT,
    MULTI_LINE_COMMENT,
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

void get_token();