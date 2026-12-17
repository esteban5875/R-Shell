#pragma once

#include <regex.h>
#include <stddef.h>

typedef enum {
    WORD,
    PIPE,
    INT,
    FLOAT,
    PATH,
    CHAR,
    FLAG,
    ASSIGN,
    REFERENCE,
    WHITESPACE,
    UNKNOWN
} TokenTypeName;

typedef struct {
    const char*    data;
    size_t         len;
    TokenTypeName  type;
} Token;

typedef struct TokenStream TokenStream;

typedef Token (*peek_fn)    (const TokenStream *ts);
typedef Token (*peek_at_fn) (int index, const TokenStream *ts);
typedef void  (*advance_fn) (TokenStream *ts);
typedef int   (*expect_fn)  (Token expected, const TokenStream *ts);


struct TokenStream {
    Token*     tokens;
    size_t     token_count;
    size_t     pos;
    peek_fn    peek_method;
    peek_at_fn peek_at_method;
    advance_fn advance_method;
    expect_fn  expect_method;
};


typedef struct {
    const TokenTypeName name;
    const char*         pattern;
    regex_t             re;
} TokenPattern;

extern TokenPattern TokenTypes[];

int Lexer(char* data, TokenStream* tokenstream_out, TokenPattern* regex_table);
void free_tokenstream(TokenStream* ts);


Token peek    (const TokenStream* ts);
Token peek_at (int index, const TokenStream* ts);
void  advance (TokenStream* ts);
int   expect  (const Token expected, const TokenStream* ts);