#pragma once

#define NO_ERROR                 0           

#define COMMAND_ALLOCATION_ERROR 1
#define COMMAND_EOF              2
#define ERROR_NOT_FOUND         -1

typedef struct {
    const int number;
    const char* message;
} Error;