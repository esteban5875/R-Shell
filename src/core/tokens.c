#include <stdlib.h>
#include <regex.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

#include "../include/tokens.h"

#define INITIAL_TOKEN_CAPACITY 128
#define TABLE_SIZE (sizeof(TokenTypes) / sizeof(TokenTypes[0]))

TokenPattern TokenTypes[] = {
    {EVAL,       "^->",                                                  {0}},
    {OPERATOR,   "^(==|!=|<=|>=|<|>|&&|\\|\\|)",                         {0}},   
    {PIPE,       "^\\|",                                                 {0}},   
    {PATH,       "^(~|[A-Za-z0-9_.-]+)?(/[A-Za-z0-9_.-]*)+",             {0}},   
    {REFERENCE,  "^\\$[A-Z]+",                                           {0}},   
    {FLAG,       "^--?",                                                 {0}},   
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

int Lexer(char* data, Token* tokenstream_out, TokenPattern* regex_table){
    int regex_compile = compile_regex(regex_table);

    if (regex_compile != 0){
        return regex_compile;
    }

    char* token = strtok(data, " ");
    size_t tokenstream_size = INITIAL_TOKEN_CAPACITY * sizeof(Token);
    size_t tokenstream_pos = 0;
    Token* tokenstream = malloc(tokenstream_size);

    if(tokenstream == NULL){
        perror("Error allocating token stream.");
        free_regex(regex_table, TABLE_SIZE);
        return 1;
    }

    while(token != NULL){
        if (!(tokenstream_pos * sizeof(Token) < tokenstream_size)){
            tokenstream_size *= 2;
            Token* tmp = realloc(tokenstream, tokenstream_size);

            if(tmp == NULL){
                perror("Error reallocating token stream.");
                free(tokenstream);
                free_regex(regex_table, TABLE_SIZE);
                return 1;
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

    memcpy(tokenstream_out, tokenstream, tokenstream_pos * sizeof(Token));
    free(tokenstream);
    free_regex(regex_table, TABLE_SIZE);

    return 0;
}
