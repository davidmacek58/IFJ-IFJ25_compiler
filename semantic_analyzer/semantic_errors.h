
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: semantic-errors.h
*Autori: xkolaca00 (Adam Koláček),
*/

#ifndef SEMANTIC_ERRORS_H
#define SEMANTIC_ERRORS_H

typedef enum {
    // No error
    SEM_OK = 0,

    // ---- Semantic error 1 (EXIT CODE 3) ----
    SEM_UNDEFINED_SYMBOL = 3,
    SEM_REDECLARATION = 3,
    SEM_UNINITIALIZED_VARIABLE = 3,
    SEM_FUNCTION_NOT_DEFINED = 3,
    SEM_FUNCTION_REDEFINITION = 3,
    SEM_PROPERTY_REDEFINITION = 3,
    SEM_GETTER_HAS_PARAMS = 3,
    SEM_SETTER_PARAM_COUNT = 3,
    SEM_INVALID_IFJ_CALL = 3,
    SEM_UNINITIALIZED_PROPERTY = 3,

    // ---- Semantic error 2 — type errors (EXIT CODE 4) ----
    SEM_TYPE_MISMATCH = 4,
    SEM_INVALID_ASSIGNMENT = 4,
    SEM_INVALID_BINARY_OP = 4,
    SEM_INVALID_UNARY_OP = 4,
    SEM_SETTER_TYPE_MISMATCH = 4,
    SEM_CONDITION_NOT_BOOL = 4,
    SEM_WRONG_ARG_TYPE = 4,
    SEM_RETURN_TYPE_MISMATCH = 4,

    // ---- Semantic error 3 — other errors (EXIT CODE 5) ----
    SEM_WRONG_ARG_COUNT = 5,
    SEM_RETURN_OUTSIDE_FUNCTION = 5,
    SEM_INVALID_IFJ_ARG_TYPE = 5,
    SEM_OTHER = 5,

} semantic_error_t;

#endif // SEMANTIC_ERRORS_H
