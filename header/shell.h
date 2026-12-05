#pragma once

#include <stddef.h>

typedef struct Args_Block {
    char* data;
    size_t len;
    Args_Block* next;
} Args_Block;


typedef struct {
    size_t argc;
    Args_Block*  argv;
} Command;

typedef int (*parse_built_in) (const char* data, Command* out);
typedef int (*exec_built_in)  (const Command* in);