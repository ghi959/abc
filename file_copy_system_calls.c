#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main() {
    int source_fd, destination_fd;
    ssize_t bytes_read, bytes_written;
    char buffer[BUFFER_SIZE];
    struct stat source_stat, destination_stat;

    source_fd = open("source.txt", O_RDONLY);
    if (source_fd < 0) {
        perror("Error opening source.txt");
        return 1;
    }

    destination_fd = open("backup.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (destination_fd < 0) {
        perror("Error creating backup.txt");
        close(source_fd);
        return 1;
    }

    while ((bytes_read = read(source_fd, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(destination_fd, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("Error writing to backup.txt");
            close(source_fd);
            close(destination_fd);
            return 1;
        }
    }

    if (bytes_read < 0) {
        perror("Error reading source.txt");
        close(source_fd);
        close(destination_fd);
        return 1;
    }

    if (close(source_fd) < 0) {
        perror("Error closing source.txt");
        close(destination_fd);
        return 1;
    }

    if (close(destination_fd) < 0) {
        perror("Error closing backup.txt");
        return 1;
    }

    if (stat("source.txt", &source_stat) < 0) {
        perror("Error getting source.txt details");
        return 1;
    }

    if (stat("backup.txt", &destination_stat) < 0) {
        perror("Error getting backup.txt details");
        return 1;
    }

    printf("Source file size: %ld bytes\n", source_stat.st_size);
    printf("Backup file size: %ld bytes\n", destination_stat.st_size);

    if (source_stat.st_size == destination_stat.st_size) {
        printf("Copy successful. File sizes match.\n");
    } else {
        printf("Copy failed. File sizes do not match.\n");
    }

    return 0;
}

/*
Ubuntu Run Commands:
cd Q3_System_Calls/Set_A_File_Copy_System_Calls
echo "This is source file data." > source.txt
gcc file_copy_system_calls.c -o file_copy
./file_copy
cat backup.txt
*/
