#pragma once

#include <stddef.h>

#include "shell.h"

typedef enum {
    ECHO, 
    UNKNOWN
} Built_In;

typedef struct {
    Built_In name;
    size_t argc;
    parse_built_in* parse_func;
    exec_built_in*  exec_func;
} Command_Lookup;

