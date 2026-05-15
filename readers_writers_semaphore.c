#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t mutex;
sem_t write_lock;
int reader_count = 0;
int shared_data = 100;

void *reader(void *arg) {
    int id = *(int *)arg;

    for (int i = 1; i <= 3; i++) {
        sem_wait(&mutex);
        reader_count++;

        if (reader_count == 1) {
            sem_wait(&write_lock);
        }

        sem_post(&mutex);

        printf("Reader %d is reading shared_data = %d\n", id, shared_data);
        sleep(1);

        sem_wait(&mutex);
        reader_count--;

        if (reader_count == 0) {
            sem_post(&write_lock);
        }

        sem_post(&mutex);

        sleep(1);
    }

    return NULL;
}

void *writer(void *arg) {
    int id = *(int *)arg;

    for (int i = 1; i <= 3; i++) {
        sem_wait(&write_lock);

        shared_data += 10;
        printf("Writer %d is writing shared_data = %d\n", id, shared_data);
        sleep(1);

        sem_post(&write_lock);

        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t readers[2], writer_thread;
    int reader_ids[2] = {1, 2};
    int writer_id = 1;

    sem_init(&mutex, 0, 1);
    sem_init(&write_lock, 0, 1);

    pthread_create(&readers[0], NULL, reader, &reader_ids[0]);
    pthread_create(&readers[1], NULL, reader, &reader_ids[1]);
    pthread_create(&writer_thread, NULL, writer, &writer_id);

    pthread_join(readers[0], NULL);
    pthread_join(readers[1], NULL);
    pthread_join(writer_thread, NULL);

    sem_destroy(&mutex);
    sem_destroy(&write_lock);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q8_IPC_Classical_Problems/Set_C_Readers_Writers_Semaphores
gcc readers_writers_semaphore.c -o readers_writers -pthread
./readers_writers
*/
