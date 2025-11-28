/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: semantic-errors.h
*Autori: xkolaca00 (Adam Koláček),
*/

#ifndef SEMANTIC_ERRORS_H
#define SEMANTIC_ERRORS_H

typedef enum {
    SEM_OK = 0,

    // ---------------------------------------------------------
    // EXIT CODE 3: Undefined errors
    // ---------------------------------------------------------
    SEM_UNDEFINED_VAR = 3,
    SEM_UNDEFINED_FUNC = 3,
    SEM_UNINITIALIZED_VARIABLE = 3,
    
    // ---------------------------------------------------------
    // EXIT CODE 4: Redefinition errors
    // ---------------------------------------------------------
    SEM_REDECLARATION_VAR = 4,
    SEM_REDEFINITION_FUNC = 4,
    SEM_PROPERTY_REDEFINITION = 4,

    // ---------------------------------------------------------
    // EXIT CODE 5: Parameter errors
    // ---------------------------------------------------------
    SEM_WRONG_ARG_COUNT = 5,
    SEM_INVALID_IFJ_ARG_TYPE = 5,
    SEM_GETTER_HAS_PARAMS = 5,
    SEM_SETTER_PARAM_COUNT = 5,

    // ---------------------------------------------------------
    // EXIT CODE 6: Typy errors
    // ---------------------------------------------------------
    SEM_TYPE_MISMATCH = 6,
    SEM_INVALID_BINARY_OP = 6,
    SEM_INVALID_UNARY_OP = 6,
    SEM_CONDITION_NOT_BOOL = 6,
    SEM_RETURN_TYPE_MISMATCH = 6,

    // ---------------------------------------------------------
    // EXIT CODE 10: Other semantic errors
    // ---------------------------------------------------------
    SEM_OTHER = 10,
    SEM_INVALID_ASSIGNMENT = 10,
    SEM_RETURN_OUTSIDE_FUNCTION = 10,
    
    // ---------------------------------------------------------
    // Internal error 
    // ---------------------------------------------------------
    SEM_INTERNAL_ERROR = 99

} semantic_error_t;

#endif // SEMANTIC_ERRORS_H