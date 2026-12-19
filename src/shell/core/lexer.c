#include <stdlib.h>
#include <regex.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

#include "../include/tokens.h"
#include "../include/error.h"

#define INITIAL_TOKEN_CAPACITY 128
#define TABLE_SIZE (sizeof(TokenTypes) / sizeof(TokenTypes[0]))

TokenPattern TokenTypes[] = {
    {PIPE,       "^\\|",                                                 {0}},   
    {PATH,       "^(~|[A-Za-z0-9_.-]+)?(/[A-Za-z0-9_.-]*)+",             {0}},   
    {REFERENCE,  "^\\$[A-Z]+",                                           {0}},   
    {FLAG,       "^--?",                                                 {0}}, 
    {ASSIGN,     "^\\=",                                                 {0}},  
    {FLOAT,      "^[0-9]+\\.[0-9]+",                                     {0}},   
    {PATH,       "^(~|[A-Za-z0-9_]*\\.[A-Za-z0-9_.-]*)",                 {0}},  
    {INT,        "^[0-9]+",                                              {0}},   
    {WORD,       "^[A-Za-z_][A-Za-z0-9_]*",                              {0}},   
    {CHAR,       "^'([^'\\\\]|\\\\.)'",                                  {0}},   
    {WHITESPACE, "^[ \t]+",                                              {0}}
};

static void free_regex(TokenPattern* regex_table, size_t count){
    for (size_t i = 0; i < count; i++)
    {
        regfree(&regex_table[i].re);
    }
}

static int compile_regex(TokenPattern* regex_table){
    
    int regex_compilation = 0;

    for (size_t i = 0; i < TABLE_SIZE; i++)
    {
        regex_compilation = regcomp(&regex_table[i].re, regex_table[i].pattern, REG_EXTENDED);

        if (regex_compilation != 0){
            perror("Error compiling regex.");
            free_regex(regex_table, i);
            break;
        }
    }
    
    return regex_compilation;
}

static const Token END_TOKEN = { NULL, 0, UNKNOWN };

Token peek(const TokenStream* ts){
    return peek_at(0, ts);
}


Token peek_at(int index, const TokenStream* ts){
    if (ts == NULL || ts->tokens == NULL) return END_TOKEN;

    long target = (long) ts->pos + index;
    if (target < 0 || (size_t) target >= ts->token_count) return END_TOKEN;

    return ts->tokens[target];
}

void advance(TokenStream* ts){
    if (ts == NULL || ts->pos >= ts->token_count) return;
    ts->pos++;
}


int expect(const Token expected, const TokenStream* ts){
    Token current = peek(ts);

    if (current.data == NULL) return 0;
    if (current.type != expected.type) return 0;

    if (expected.data != NULL){;
        if (current.len == expected.len && strncmp(current.data, expected.data, expected.len) == 0){
            advance(ts);
            return 1;
        }

        else {
            perror("Unexpected token.");
            return 0;
        }
    }

    return 0;
}

void free_tokenstream(TokenStream* ts){
    if (ts == NULL) return;
    free(ts->tokens);
    ts->tokens      = NULL;
    ts->token_count = 0;
    ts->pos         = 0;
}

int Lexer(char* data, TokenStream* tokenstream_out, TokenPattern* regex_table){
    tokenstream_out->tokens      = NULL;
    tokenstream_out->token_count = 0;
    tokenstream_out->pos         = 0;

    int regex_compile = compile_regex(regex_table);

    if (regex_compile != 0){
        return LEXER_ERROR;
    }

    char* token = strtok(data, " ");
    size_t tokenstream_size = INITIAL_TOKEN_CAPACITY * sizeof(Token);
    size_t tokenstream_pos = 0;
    Token* tokenstream = malloc(tokenstream_size);

    if(tokenstream == NULL){
        perror("Error allocating token stream.");
        free_regex(regex_table, TABLE_SIZE);
        return LEXER_ERROR;
    }

    while(token != NULL){
        if (!(tokenstream_pos * sizeof(Token) < tokenstream_size)){
            tokenstream_size *= 2;
            Token* tmp = realloc(tokenstream, tokenstream_size);

            if(tmp == NULL){
                perror("Error reallocating token stream.");
                free(tokenstream);
                free_regex(regex_table, TABLE_SIZE);
                return LEXER_ERROR;
            }

            tokenstream = tmp;
        }

        bool matches = false;

        tokenstream[tokenstream_pos].data = token;
        tokenstream[tokenstream_pos].len  = strlen(token);

        for (size_t i = 0; i < TABLE_SIZE; i++)
        {
            if (regexec(&regex_table[i].re, token, 0, NULL, 0) == 0)
            {
                matches = true;
                tokenstream[tokenstream_pos].type = regex_table[i].name;
                break;
            }
        }

        if(!matches) {
            tokenstream[tokenstream_pos].type = UNKNOWN;
        }

        token = strtok(NULL, " ");
        tokenstream_pos++;
    }

    tokenstream_out->tokens             = tokenstream;
    tokenstream_out->token_count        = tokenstream_pos;
    tokenstream_out->pos                = 0;
    tokenstream_out->advance_method     = advance;
    tokenstream_out->expect_method      = expect;
    tokenstream_out->peek_at_method     = peek_at;
    tokenstream_out->peek_method        = peek;


    free_regex(regex_table, TABLE_SIZE);

    return (int) tokenstream_pos;
}
