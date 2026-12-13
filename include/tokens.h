#pragma once

typedef enum {
    WORD,
    PIPE,
    OPERATOR,
    EVAL,
    STRING,
    INT,
    FLOAT,
    STRING,
    PATH,
    CHAR,
    FLAG,
    WHITESPACE,
    UNKNOWN
} TokenTypeName;

typedef struct Token Token; 

struct Token {
    const char*    data;
    size_t         len;
    TokenTypeName  type;
    Token*         next;
};

typedef struct {
    Token *head;
    Token *tail;
} TokenStream;


typedef struct {
    const TokenTypeName name;
    const char*         nameString;
    const char*         pattern;
    regex_t             re;
} TokenPattern;

int Match(const char* data);
int Divide(const char* data);
