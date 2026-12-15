#pragma once

#include <regex.h>
#include <stddef.h>

typedef enum {
    WORD,
    PIPE,
    OPERATOR,
    EVAL,
    INT,
    FLOAT,
    PATH,
    CHAR,
    FLAG,
    REFERENCE,
    WHITESPACE,
    UNKNOWN
} TokenTypeName;

typedef struct {
    const char*    data;
    size_t         len;
    TokenTypeName  type;
} Token;


typedef struct {
    const TokenTypeName name;
    const char*         pattern;
    regex_t             re;
} TokenPattern;

extern TokenPattern TokenTypes[];

int Lexer(char* data, Token* tokenstream_out, TokenPattern* regex_table);
