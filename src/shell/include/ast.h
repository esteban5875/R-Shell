#pragma once

#include <stdbool.h>
#include <stddef.h>

#include "tokens.h"

enum builtin_Names : int;

typedef struct AST AST;

typedef enum ValueType {
    VALUE_INT,
    VALUE_FLOAT,
    VALUE_CHAR,
    VALUE_STRING,
    VALUE_REFERENCE,
    VALUE_PATH
} ValueType;

struct AST
{
    enum {
        AST_VALUE,
        AST_COMMAND,
        AST_PIPE,
        AST_ASSIGN,
        AST_FLAG,
    } tag;

    union {
        struct AST_VALUE {
            ValueType type;
            union {
                int integer;
                float floating_point;
                char* string;
                char character;
                char* reference;
                char* path;
            } value_data;
        } AST_VALUE;

        struct AST_COMMAND {
            bool is_builtin;
            union {
                enum builtin_Names name_builtin;
                char*              name_external;
            } name;
            struct AST_FLAG*   argv;
            size_t argc;
        } AST_COMMAND;

        struct AST_FLAG {
            char* name;
            AST*   values;
            size_t value_count;
        } AST_FLAG;

        struct AST_ASSIGN {
            char* name;
            struct AST_VALUE value;
        } AST_ASSIGN;

        struct AST_PIPE {
            struct AST_COMMAND left;
            struct AST_COMMAND right;
        } AST_PIPE;
    } data;
};

int  Parse(const Token* tokens, size_t count, AST* out);

void ast_free(AST* node);
