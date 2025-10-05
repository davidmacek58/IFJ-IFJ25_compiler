/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: scanner.c
*Autori: xmacekd00 (David Macek),
*/

#include "token.h"
#include <stdio.h>
#include <stdlib.h>

typedef enum{
    CT_ZERO,
    CT_NON_ZERO_NUM,
    CT_LETTER_I,
    CT_NON_I_LETTER,
    CT_UNDERSCORE,
    CT_DOUBLE_QUOTE,
    CT_SLASH,
    CT_OTHER_SPECIAL_CHARS,
    CT_EQ_SIGN,
    CT_LESSER,
    CT_GREATER,
    CT_EXCL_MARK,
    CT_INVALID_CHAR,
    CT_AND,
    CT_OR
}char_type;

typedef struct
{
    FILE* in;
    int has_next_char;
    int next_char;
}reader;




/*
*@brief function gets characters from stdin one by one and analyzes the longest possible lexical units
*@param token pointer to a structure, where will be the data about processed token stored
*@note function allocates memory for token->rt, caller must deallocate it, if token type is TT_INVALID
*@return error code
*/
//int  get_token(token_t* token);

/*
*@brief struct for storing raw token text
*@return pointer to initialized raw_token, NULL if malloc error
*/
//raw_token* raw_token_init();

/*
*@brief deallocs raw_token
*@param rt pointer to raw token
*/
//void raw_token_dispose(raw_token* rt);

/*
*@brief append c to rt
*@param rt pointer to array, where will be char c added
*@param c character to be appended 
*/
//int raw_token_addchar(raw_token* rt, char c);

/*
*@brief Funct processes a single character token and assigns its type
*@param token pointer to the token that is currently being processed
*@param token_char analyzed character
*@return error code
*@note token type is TT_INVALID if character is unknown 
*@note function set of token.type and token.attrib.char
*/
//int special_char_state(token_t* token, char token_char);

/*
*@brief function returns whether is char c a letter, number, some specific character or other unspecified character 
*@param c character
*@return type of a character, if unknown character type=INVALID
*/
//char_type get_char_type(char c);

