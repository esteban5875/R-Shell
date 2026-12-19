#include <stdlib.h>
#include <stdio.h>
#include <sys/mount.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/reboot.h>

#include "./include/error.h"
#include "./include/tokens.h"

#define COMMAND_STRING_INITIAL_SIZE 128
#define POSSIBLE_ERRORS (sizeof(ERROR_LOOKUP_TABLE) / sizeof(ERROR_LOOKUP_TABLE[0]))

static const Error ERROR_LOOKUP_TABLE[] = {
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

static int get_command(char** command_out, size_t* capacity){
    int current;                       
    size_t pos = 0;

    printf("?: ");
    fflush(stdout);

    while ((current = fgetc(stdin)) != '\n' && current != EOF) {
        if (pos + 1 >= *capacity) {
            size_t new_size = *capacity * 2;
            char* tmp = realloc(*command_out, new_size);

            if (tmp == NULL) return COMMAND_ALLOCATION_ERROR;

            *command_out = tmp;
            *capacity = new_size;      
        }

        (*command_out)[pos++] = (char) current;
    }

    (*command_out)[pos] = '\0';

    if (current == EOF && pos == 0) return COMMAND_EOF;  
    return NO_ERROR;
}


static int init(const int is_init) {
    if (is_init == 1) {
        if (
            mount("proc",     "/proc", "proc",     0, NULL) == 0 && mount("sysfs",    "/sys",  "sysfs",    0, NULL) == 0  && \
            mount("devtmpfs", "/dev",  "devtmpfs", 0, NULL) == 0
        )  
        {
            setsid();
            int fd = open("/dev/console", O_RDWR);
            if (fd >= 0) { ioctl(fd, TIOCSCTTY, 0); dup2(fd, 0); dup2(fd, 1); dup2(fd, 2); }
            return 1;
        } else {
            perror("Error mounting filesystem");
            return 0;
        
        }
    }
}

int main()
{
    const int is_init = (getpid() == 1);

    int init_att = init(is_init);

    if (init_att == 1){
        size_t capacity = COMMAND_STRING_INITIAL_SIZE;
        char*  command = malloc(capacity);
        
        if (command == NULL){
            int error = get_error_index(COMMAND_ALLOCATION_ERROR);
            
            printf("Error: %s\n", ERROR_LOOKUP_TABLE[error].message);

            return ERROR_LOOKUP_TABLE[error].number;
        }


        for (;;) {
            int rc = get_command(&command, &capacity);

            if (rc == COMMAND_EOF) {
                if (is_init) { clearerr(stdin); putchar('\n'); continue; }
                break;                                  
            }
            
            if (rc != NO_ERROR) {
                int e = get_error_index(rc);
                if (e == ERROR_NOT_FOUND) printf("Error: Unexpected unknown error.\n");
                else                      printf("Error: %s\n", ERROR_LOOKUP_TABLE[e].message);
                if (is_init) continue;                   // PID 1 can't exit
                free(command);
                return (e == ERROR_NOT_FOUND) ? 1 : ERROR_LOOKUP_TABLE[e].number;
            }

            printf("%s\n", command);                     // later: parse/execute here
        }
            
        free(command);
    }


    if (is_init) {
        sync();
        reboot(RB_POWER_OFF);                        
        for (;;) pause();                            // fallback, never return
    }
    
    return 0;
}
