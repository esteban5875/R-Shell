#pragma once

#include <errno.h>


#define ERROR_TABLE(X)                                                          \
    X(NO_ERROR,                 0, "No error.")                                 \
    X(COMMAND_ALLOCATION_ERROR, 1, "Error allocating command.")                 \
    X(COMMAND_EOF,              2, "End of input.")                             \
    X(PARSE_UNEXPECTED_TOKEN,   3, "Unexpected token.")                         \
    X(PARSE_NOT_IMPLEMENTED,    4, "Parser feature not implemented.")           \
    X(PARSE_EXPECTED_COMMAND,   5, "Must start line with a command.")           \
    X(INIT_MOUNT_ERROR,         6, "Error mounting filesystem.")                \
    X(LEXER_ERROR,             -1, "Lexer error.")                              \
    X(ERROR_NOT_FOUND,         -2, "Unexpected unknown error.")                 \
    X(LEXER_REGEX_ERROR,       -3, "Error compiling regex.")                    \
    X(LEXER_ALLOCATION_ERROR,  -4, "Error allocating token stream.")

#define ERROR_ENUM_ENTRY(name, value, message) name = value,

typedef enum {
    ERROR_TABLE(ERROR_ENUM_ENTRY)
} ErrorCode;

typedef struct {
    const int number;
    const char* message;
} Error;

const char* error_message(int code);

int report_error(int code, int err);

#define RETURN_ERROR(code) return report_error((code), 0)

#define RETURN_ERRNO(code) return report_error((code), errno)
