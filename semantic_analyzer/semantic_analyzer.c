
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: semantic-analyzer.c
*Autori: xkolaca00 (Adam Koláček),
*/

#include "semantic_checks.h"
#include "semantic_analyzer.h"
#include "semantic_errors.h"
#include "ast_builder_ext.h"
#include <stdlib.h>
#include <string.h>

char* my_strdup(const char* s) {
    if (!s) return NULL;
    size_t len = strlen(s);
    char* copy = malloc(len + 1);
    if (!copy) return NULL;
    memcpy(copy, s, len);
    copy[len] = '\0';
    return copy;
}

// Přidání IFJ vestavěných funkcí (zadání vyžaduje)
static void insert_builtin_functions(semantic_context_t* ctx)
{
    ST_data* print_fun = malloc(sizeof(ST_data));
    print_fun->name = my_strdup("print");
    print_fun->item_type = ST_IFJ_FUNCT;
    //POTLACENI WARNINGU
    (void)ctx;
}

void init_semantic_context(semantic_context_t* ctx)
{
    scope_stack_init(&ctx->scopes);

    symtable_t global;
    symtable_init(&global);

    scope_stack_push(&ctx->scopes, global);
    ctx->global_scope = global;

    insert_builtin_functions(ctx);
}

semantic_error_t semantic_analyze(ast_statement_node* root, ast_statement_node_ext** out_ext) {
    if (!root || !out_ext) return SEM_OK;

    semantic_context_t ctx = {0};
    ctx.global_scope = NULL;
    ctx.current_function = NULL;
    ctx.current_class = NULL;
    ctx.inside_function = 0;

    // Build AST_EXT strom
    *out_ext = build_statement_ext(&ctx, root);

    return SEM_OK;
}
