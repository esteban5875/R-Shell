#include "../header/shell.h"

#include <string.h>

int parse_echo(const char* data, Command* out){
    if (strlen(data) == strlen("echo")){
        out->argc = 0;
        out->argv = NULL;
        return 1;
    }

    size_t prefix_len = strlen("echo ");

    char text[strlen(data) - prefix_len + 1];
    
    strcpy(text, data + prefix_len);

    char* tokenized_text = strtok(text, " ");

    if (strcmp(tokenized_text, "-env")){
        out->argc++;
        out->argv->data =  tokenized_text;
        out->argv->len  =  strlen(tokenized_text);
        return 1;
    }

    out->argc++;
    out->argv->data = text;
    out->argv->len  = strlen(text);

    return 1;
};

int exec_echo(const Command* in){
    if(in->argc == 1 && strcmp(in->argv->data, "-env")){
        
    }
};