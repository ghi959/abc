#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define SHM_NAME "/player_score_shm"

int main() {
    int shm_fd;
    int *score;

    shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd < 0) {
        perror("shm_open failed");
        return 1;
    }

    if (ftruncate(shm_fd, sizeof(int)) < 0) {
        perror("ftruncate failed");
        return 1;
    }

    score = (int *)mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (score == MAP_FAILED) {
        perror("mmap failed");
        return 1;
    }

    *score = 0;

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        for (int i = 0; i < 3; i++) {
            sleep(1);
            printf("Leaderboard UI reads score = %d\n", *score);
        }

        munmap(score, sizeof(int));
        close(shm_fd);
        return 0;
    } else {
        int values[3] = {100, 200, 300};

        for (int i = 0; i < 3; i++) {
            *score = values[i];
            printf("Game engine updated score to %d\n", *score);
            sleep(1);
        }

        wait(NULL);

        munmap(score, sizeof(int));
        close(shm_fd);
        shm_unlink(SHM_NAME);

        printf("POSIX shared memory cleaned up.\n");
    }

    return 0;
}

/*
Ubuntu Run Commands:
cd Q7_Shared_Memory/Set_C_POSIX_Shared_Score
gcc posix_shared_score.c -o posix_shared_score
./posix_shared_score
*/
