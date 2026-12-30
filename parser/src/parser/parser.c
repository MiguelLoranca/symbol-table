#include "parser/parser.h"
#include "lexer/lexer.h"
#include "utils/error_list.h"

#include <stdio.h>
#include <stdbool.h>

/* readable name of a token type, for error messages */
static const char *token_name(TokenType type)
{
    switch (type) {
    case TOK_IDENTIFIER:
        return "an identifier";
    case TOK_INTEGER:
        return "an integer";
    case TOK_LPAREN:
        return "'('";
    case TOK_RPAREN:
        return "')'";
    case TOK_LBRACE:
        return "'{'";
    case TOK_RBRACE:
        return "'}'";
    case TOK_LBRACKET:
        return "'['";
    case TOK_RBRACKET:
        return "']'";
    case TOK_SEMICOLON:
        return "';'";
    case TOK_KW_IF:
        return "'if'";
    case TOK_KW_FOR:
        return "'for'";
    case TOK_KW_WHILE:
        return "'while'";
    case TOK_KW_DO:
        return "'do'";
    case TOK_KW_RETURN:
        return "'return'";
    default:
        return "a different token";
    }
}

int Parser_init(Parser *p, const char *src_path, ErrorList *errors)
{
    Lexer *l = lexer_lex(src_path);
    if (!l) {
        ErrorList_add(errors, 0, 0, "could not open or tokenize the file");
        return 1;
    }

    p->lexer = l;
    p->tokens = lexer_tokens(l);
    p->tok_pos = 0;

    // The arena must be initialized by the AST
    p->a = NULL;

    // Borrowed pointer to the error list, which must be initialized and freed by the caller
    p->errors = errors;

    return 0;
}

void Parser_deinit(Parser *p)
{
    if (!p) {
        return;
    }

    lexer_deinit(&p->lexer);
    p->tokens = NULL;
    p->tok_pos = 0;
    p->a = NULL;
    p->errors = NULL;
}

const Token *Parser_peek_ahead(const Parser *p, size_t n)
{
    // NULL if out of range
    return token_arr_at(p->tokens, p->tok_pos + n);
}

const Token *Parser_peek(const Parser *p)
{
    return Parser_peek_ahead(p, 0);
}

const Token *Parser_advance(Parser *p)
{
    const Token *t = Parser_peek(p);
    if (t) {
        p->tok_pos++;
    }
    return t;
}

bool Parser_check(const Parser *p, TokenType type)
{
    const Token *t = Parser_peek(p);
    return t && t->type == type;
}

bool Parser_match(Parser *p, TokenType kind)
{
    if (Parser_check(p, kind)) {
        p->tok_pos++;
        return true;
    }
    return false;
}

const Token *Parser_expect(Parser *p, TokenType type)
{
    if (Parser_check(p, type)) {
        return Parser_advance(p);
    }

    const Token *t = Parser_peek(p);
    if (!t || t->type == TOK_EOF) {
        ErrorList_add(p->errors, t ? t->line : -1, t ? t->col : -1,
                      "expected %s, found end of file", token_name(type));
    } else {
        ErrorList_add(p->errors, t->line, t->col, "expected %s, found '%s'",
                      token_name(type), t->lexeme);
    }

    return NULL;
}