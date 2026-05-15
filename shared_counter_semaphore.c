#include <stdio.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <semaphore.h>

#define SHM_KEY 5678

typedef struct {
    int counter;
    sem_t mutex;
} SharedData;

int main() {
    int shmid = shmget(SHM_KEY, sizeof(SharedData), IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget failed");
        return 1;
    }

    SharedData *data = (SharedData *)shmat(shmid, NULL, 0);
    if (data == (SharedData *)-1) {
        perror("shmat failed");
        return 1;
    }

    data->counter = 0;
    sem_init(&data->mutex, 1, 1);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        for (int i = 0; i < 10; i++) {
            sem_wait(&data->mutex);
            printf("Reader sees stock price counter = %d\n", data->counter);
            sem_post(&data->mutex);
            usleep(150000);
        }

        shmdt(data);
        return 0;
    } else {
        for (int i = 0; i < 10; i++) {
            sem_wait(&data->mutex);
            data->counter++;
            printf("Writer incremented counter to %d\n", data->counter);
            sem_post(&data->mutex);
            usleep(100000);
        }

        wait(NULL);

        sem_destroy(&data->mutex);
        shmdt(data);
        shmctl(shmid, IPC_RMID, NULL);

        printf("Shared memory cleaned up.\n");
    }

    return 0;
}

/*
Ubuntu Run Commands:
cd Q7_Shared_Memory/Set_B_Shared_Counter_Semaphore
gcc shared_counter_semaphore.c -o shared_counter -pthread
./shared_counter
*/
