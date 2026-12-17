#pragma once

#define NO_ERROR                 0           

#define COMMAND_ALLOCATION_ERROR 1
#define COMMAND_EOF              2
#define PARSE_UNEXPECTED_TOKEN   3
#define PARSE_NOT_IMPLEMENTED    4
#define LEXER_ERROR             -1

#define ERROR_NOT_FOUND         -2

typedef struct {
    const int number;
    const char* message;
} Error;