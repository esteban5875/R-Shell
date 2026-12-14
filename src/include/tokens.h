#pragma once

#include <regex.h>
#include <stddef.h>

typedef enum {
    WORD,
    PIPE,
    OPERATOR,
    EVAL,
    STRING,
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

int Tokenize(char data[], Token* out_stream);

