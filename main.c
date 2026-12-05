#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

int main(void)
{
    char* command = NULL;
    size_t size = 0;
    ssize_t read;
    
    while (printf(">> ") && (read = getline(&command, &size, stdin)) != -1)
    {
        printf("%s", command);
    }

    free(command);
    return 0;
}
