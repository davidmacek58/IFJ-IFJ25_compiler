
/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: semantic-analyzer.c
*Autori: xkolaca00 (Adam Koláček),
*/

#include "semantic_checks.h"
#include "semantic_analyzer.h"
#include "ast_builder_ext.h"
#include "semantic_errors.h"
#include <stdlib.h>

// Přidání IFJ vestavěných funkcí (zadání vyžaduje)
static void insert_builtin_functions(semantic_context_t* ctx)
{
    // TODO: doplnit definice funkcí IFJ.<name>
    // Pozor na chyták: některé IFJ funkce mají pevné typy a počty argumentů.
}

static void init_semantic_context(semantic_context_t* ctx)
{
    scope_stack_init(&ctx->scopes);

    // vytvořit globální scope
    symtable_t global;
    symtable_init(&global);

    // push globálního scope
    scope_stack_push(&ctx->scopes, global);
    ctx->global_scope = global;

    insert_builtin_functions(ctx);
}

semantic_error_t semantic_analyze(
    ast_statement_node* root,
    ast_statement_node_ext** out_ext
){
    semantic_context_t ctx;
    init_semantic_context(&ctx);

    semantic_error_t err = check_statement(&ctx, root);
    if (err != SEM_OK) {
        *out_ext = NULL;
        return err;
    }

    *out_ext = build_statement_ext(&ctx, root);

    scope_stack_dispose(&ctx.scopes);

    return SEM_OK;
}
