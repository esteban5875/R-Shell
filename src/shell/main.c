#include <stdlib.h>
#include <stdio.h>
#include <sys/mount.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/reboot.h>

#include "./include/error.h"
#include "./include/tokens.h"

#define COMMAND_STRING_INITIAL_SIZE 128

static int get_command(char** command_out, size_t* capacity){
    int current;                       
    size_t pos = 0;

    printf("?: ");
    fflush(stdout);

    while ((current = fgetc(stdin)) != '\n' && current != EOF) {
        if (pos + 1 >= *capacity) {
            size_t new_size = *capacity * 2;
            char* tmp = realloc(*command_out, new_size);

            if (tmp == NULL) RETURN_ERRNO(COMMAND_ALLOCATION_ERROR);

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
    if (is_init != 1) return NO_ERROR;

    if (
        mount("proc",     "/proc", "proc",     0, NULL) == 0 && mount("sysfs",    "/sys",  "sysfs",    0, NULL) == 0  && \
        mount("devtmpfs", "/dev",  "devtmpfs", 0, NULL) == 0
    )
    {
        setsid();
        int fd = open("/dev/console", O_RDWR);
        if (fd >= 0) { ioctl(fd, TIOCSCTTY, 0); dup2(fd, 0); dup2(fd, 1); dup2(fd, 2); }
        return NO_ERROR;
    }

    RETURN_ERRNO(INIT_MOUNT_ERROR);
}

int main()
{
    const int is_init = (getpid() == 1);

    int init_att = init(is_init);

    if (init_att == NO_ERROR){
        size_t capacity = COMMAND_STRING_INITIAL_SIZE;
        char*  command = malloc(capacity);
        
        if (command == NULL) RETURN_ERRNO(COMMAND_ALLOCATION_ERROR);


        for (;;) {
            int rc = get_command(&command, &capacity);

            if (rc == COMMAND_EOF) {
                if (is_init) { clearerr(stdin); putchar('\n'); continue; }
                break;                                  
            }
            
            if (rc != NO_ERROR) {                        // already reported where it happened
                if (is_init) continue;                   // PID 1 can't exit
                free(command);
                return rc;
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
