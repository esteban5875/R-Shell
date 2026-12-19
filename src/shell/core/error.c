#include <stdio.h>
#include <string.h>

#include "../include/error.h"

#define ERROR_TABLE_ENTRY(name, value, message) { value, message },

static const Error ERROR_LOOKUP_TABLE[] = {
    ERROR_TABLE(ERROR_TABLE_ENTRY)
};

#define POSSIBLE_ERRORS (sizeof(ERROR_LOOKUP_TABLE) / sizeof(ERROR_LOOKUP_TABLE[0]))

const char* error_message(int code){
    for (size_t i = 0; i < POSSIBLE_ERRORS; i++)
    {
        if (ERROR_LOOKUP_TABLE[i].number == code){
            return ERROR_LOOKUP_TABLE[i].message;
        }
    }

    return "Unexpected unknown error.";
}

int report_error(int code, int err){
    if (err != 0) fprintf(stderr, "Error: %s (%s)\n", error_message(code), strerror(err));
    else          fprintf(stderr, "Error: %s\n", error_message(code));

    return code;
}
