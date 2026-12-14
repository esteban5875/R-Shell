#include <stdlib.h>

#include "../include/tokens.h"

#define INITIAL_TOKEN_CAPACITY 128

static TokenPattern TokenTypes[] = {
    {EVAL,       "^->",                                                  {0}},
    {OPERATOR,   "^(==|!=|<=|>=|<|>|=|&&|\\|\\|)",                       {0}},   // comparison: == != < > <= >=   assignment: =   binary: && ||
    {PIPE,       "^\\|",                                                 {0}},   // lone | (after OPERATOR so "||" is not two pipes)
    {PATH,       "^(~|[A-Za-z0-9_.-]+)?(/[A-Za-z0-9_.-]*)+",             {0}},   // Path/Path/..., /abs/path, ./rel, ../up, ~/home, dir/
    {REFERENCE,  "^\\$[A-Z]+",                                           {0}},   // $VAR (uppercase only)
    {FLAG,       "^--?",                                                 {0}},   // "-" or "--"; the flag name is the WORD that follows
    {FLOAT,      "^[0-9]+\\.[0-9]+",                                     {0}},   // 3.14
    {PATH,       "^(~|[A-Za-z0-9_]*\\.[A-Za-z0-9_.-]*)",                 {0}},   // no slash: a.txt, .bashrc, ., .., ~
    {INT,        "^[0-9]+",                                              {0}},   // 42
    {WORD,       "^[A-Za-z_][A-Za-z0-9_]*",                              {0}},   // echo, type, cd
    {STRING,     "^\"([^\"\\\\]|\\\\.)*\"",                              {0}},   // "hello world" (escapes allowed)
    {CHAR,       "^'([^'\\\\]|\\\\.)'",                                  {0}},   // 'a', '\n'
    {WHITESPACE, "^[ \t]+",                                              {0}}
};
