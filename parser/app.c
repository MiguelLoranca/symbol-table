#include <lexer/lexer.h>

#include "parser/parser.h"
#include "parser/ast.h"
#include "utils/error_list.h"

#include <lexer/token_arr.h>
#include <stdio.h>
#include <stdlib.h>

static const char *resolve_path(const int argc, char **argv);

int main(int argc, char **argv)
{
    const char *src_path = resolve_path(argc, argv);
    int status = EXIT_FAILURE;

    ErrorList errors;
    ErrorList_init(&errors);

    Parser p;
    if (Parser_init(&p, src_path, &errors) != 0) {
        goto cleanup;
    }

    AST *ast = AST_parse(&p);
    Parser_deinit(&p);
    if (!ast) {
        goto cleanup;
    }

    AST_print(ast, stdout);
    status = EXIT_SUCCESS;

cleanup:
    ErrorList_print(&errors, src_path, stderr);
    AST_deinit(&ast);
    ErrorList_deinit(&errors);
    return status;
}

static const char *resolve_path(const int argc, char **argv)
{
    const char *DEFAULT_PATH = "source.c";

    if (argc == 2) {
        return argv[1];
    }

    if (argc > 2) {
        fprintf(stderr, "usage > %s [path]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    fprintf(stderr, "no path was given, using default '%s'\n", DEFAULT_PATH);
    return DEFAULT_PATH;
}
