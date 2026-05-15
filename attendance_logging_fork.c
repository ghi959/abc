#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main() {
    pid_t pid;
    int fd;

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        char child_msg[100];

        printf("Child Process: PID = %d, Parent PID = %d\n", getpid(), getppid());

        fd = open("attendance.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (fd < 0) {
            perror("Child open failed");
            exit(1);
        }

        snprintf(child_msg, sizeof(child_msg), "Child attended. PID = %d, Parent PID = %d\n",
                 getpid(), getppid());

        write(fd, child_msg, strlen(child_msg));
        close(fd);

        exit(0);
    } else {
        char parent_msg[100];

        wait(NULL);

        printf("Parent Process: PID = %d, Child PID = %d\n", getpid(), pid);

        fd = open("attendance.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (fd < 0) {
            perror("Parent open failed");
            return 1;
        }

        snprintf(parent_msg, sizeof(parent_msg), "Parent attended. PID = %d, Child PID = %d\n",
                 getpid(), pid);

        write(fd, parent_msg, strlen(parent_msg));
        close(fd);

        printf("Attendance logged in attendance.txt\n");
    }

    return 0;
}

/*
Ubuntu Run Commands:
cd Q3_System_Calls/Set_B_Attendance_Logging_Fork
gcc attendance_logging_fork.c -o attendance_logging
./attendance_logging
cat attendance.txt
*/
