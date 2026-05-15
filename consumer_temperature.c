#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_KEY 1234
#define COUNT 5

int main() {
    int shmid;
    int *temperatures;

    shmid = shmget(SHM_KEY, COUNT * sizeof(int), 0666);
    if (shmid < 0) {
        perror("shmget failed. Run producer first");
        return 1;
    }

    temperatures = (int *)shmat(shmid, NULL, 0);
    if (temperatures == (int *)-1) {
        perror("shmat failed");
        return 1;
    }

    printf("Consumer reading temperature values:\n");
    for (int i = 0; i < COUNT; i++) {
        printf("Temperature[%d] = %d°C\n", i, temperatures[i]);
    }

    shmdt(temperatures);

    if (shmctl(shmid, IPC_RMID, NULL) < 0) {
        perror("shmctl failed");
        return 1;
    }

    printf("Shared memory destroyed successfully.\n");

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
