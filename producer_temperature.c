#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define SHM_KEY 1234
#define COUNT 5

int main() {
    int shmid;
    int *temperatures;
    int values[COUNT] = {28, 29, 31, 30, 27};

    shmid = shmget(SHM_KEY, COUNT * sizeof(int), IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget failed");
        return 1;
    }

    temperatures = (int *)shmat(shmid, NULL, 0);
    if (temperatures == (int *)-1) {
        perror("shmat failed");
        return 1;
    }

    printf("Producer writing temperature values:\n");
    for (int i = 0; i < COUNT; i++) {
        temperatures[i] = values[i];
        printf("Written temperature[%d] = %d°C\n", i, temperatures[i]);
        sleep(1);
    }

    shmdt(temperatures);
    printf("Producer finished writing data.\n");

    return 0;
}

/*
Ubuntu Run Commands:
cd Q7_Shared_Memory/Set_A_Temperature_Producer_Consumer
gcc producer_temperature.c -o producer_temperature
gcc consumer_temperature.c -o consumer_temperature
./producer_temperature
./consumer_temperature
*/
