#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int fd[2];
    pid_t pid;
    char message[] = "Hello from parent";
    char buffer[100];

    if (pipe(fd) < 0) {
        perror("pipe failed");
        return 1;
    }

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        close(fd[1]);

        int bytes = read(fd[0], buffer, sizeof(buffer) - 1);
        if (bytes < 0) {
            perror("read failed");
            exit(1);
        }

        buffer[bytes] = '\0';

        for (int i = 0; buffer[i] != '\0'; i++) {
            buffer[i] = toupper((unsigned char)buffer[i]);
        }

        printf("Child received uppercase message: %s\n", buffer);

        close(fd[0]);
        exit(0);
    } else {
        close(fd[0]);

        write(fd[1], message, strlen(message));
        close(fd[1]);

        wait(NULL);
        printf("Parent sent message: %s\n", message);
    }

    return 0;
}

/*
Ubuntu Run Commands:
cd Q3_System_Calls/Set_C_Pipe_Parent_Child
gcc pipe_parent_child_uppercase.c -o pipe_demo
./pipe_demo
*/
