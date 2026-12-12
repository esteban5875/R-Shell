#include <stdlib.h>
#include <stdio.h>

#include "./include/error.h"

#define COMMAND_STRING_INITIAL_SIZE 128
#define POSSIBLE_ERRORS             1

static const Error ERROR_LOOKUP_TABLE[POSSIBLE_ERRORS] = {
    {COMMAND_ALLOCATION_ERROR, "Error allocating command."}
};

static size_t get_error_index(const int error){
    for (size_t i = 0; i < POSSIBLE_ERRORS; i++)
    {
        if (ERROR_LOOKUP_TABLE[i].number == error){
            return i;
        }   
    }

    return ERROR_NOT_FOUND;
}

static int get_command(char** command_out, const size_t out_size){
    char current;
    size_t current_pos = 0;
    
    printf("?: ");
    fflush(stdout);

    while((current = fgetc(stdin)) != '\n' && current != EOF) {
        if (current_pos + 1 >= out_size) {
            size_t new_size = out_size * 2;
            char* tmp = realloc(*command_out, new_size);
            
            if (tmp == NULL){
                return COMMAND_ALLOCATION_ERROR;
            }

            *command_out = tmp;
        }

        (*command_out)[current_pos++] = (char) current;
    }

    (*command_out)[current_pos] = '\0';
    return NO_ERROR;
}

int main()
{
    char*  command = malloc(COMMAND_STRING_INITIAL_SIZE);
    
    if (command == NULL){
        int error = get_error_index(COMMAND_ALLOCATION_ERROR);
        
        printf("Error: %s\n", ERROR_LOOKUP_TABLE[error].message);

        return ERROR_LOOKUP_TABLE[error].number;
    }

    int read_command = get_command(&command, COMMAND_STRING_INITIAL_SIZE);

    if (read_command != NO_ERROR) {
        int error = get_error_index(read_command);
        
        if(error == ERROR_NOT_FOUND){
            printf("Error: Unexpected unknown error.");
            free(command);
            return 1;
        }

        printf("Error: %s\n", ERROR_LOOKUP_TABLE[error].message);
        free(command);
        
        return ERROR_LOOKUP_TABLE[error].number;
    }

    printf("%s\n", command);
    free(command);
    
    return 0;
}
