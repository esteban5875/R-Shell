#include <stdlib.h>

#include "../include/tokens.h"

#define INITIAL_TOKEN_CAPACITY 128

static TokenPattern TokenTypes[] = {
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
    {STRING,     "^\"([^\"\\\\]|\\\\.)*\"",                              {0}},  
    {CHAR,       "^'([^'\\\\]|\\\\.)'",                                  {0}},   
    {WHITESPACE, "^[ \t]+",                                              {0}}
};
