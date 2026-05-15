#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define PRODUCE_COUNT 10
#define CONSUMER_COUNT 3

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

sem_t empty;
sem_t full;
sem_t mutex;

void *producer(void *arg) {
    for (int item = 1; item <= PRODUCE_COUNT; item++) {
        sem_wait(&empty);
        sem_wait(&mutex);

        buffer[in] = item;
        printf("Producer added item %d at shelf position %d\n", item, in);
        in = (in + 1) % BUFFER_SIZE;

        sem_post(&mutex);
        sem_post(&full);

        sleep(1);
    }

    return NULL;
}

void *consumer(void *arg) {
    int customer_id = *(int *)arg;

    for (int i = 0; i < PRODUCE_COUNT / CONSUMER_COUNT + 2; i++) {
        sem_wait(&full);
        sem_wait(&mutex);

        int item = buffer[out];
        printf("Customer %d consumed item %d from shelf position %d\n",
               customer_id, item, out);
        out = (out + 1) % BUFFER_SIZE;

        sem_post(&mutex);
        sem_post(&empty);

        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t producer_thread;
    pthread_t consumer_threads[CONSUMER_COUNT];
    int consumer_ids[CONSUMER_COUNT] = {1, 2, 3};

    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);

    pthread_create(&producer_thread, NULL, producer, NULL);

    for (int i = 0; i < CONSUMER_COUNT; i++) {
        pthread_create(&consumer_threads[i], NULL, consumer, &consumer_ids[i]);
    }

    pthread_join(producer_thread, NULL);

    for (int i = 0; i < CONSUMER_COUNT; i++) {
        pthread_cancel(consumer_threads[i]);
        pthread_join(consumer_threads[i], NULL);
    }

    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q8_IPC_Classical_Problems/Set_A_Producer_Consumer_Semaphores
gcc producer_consumer_semaphores.c -o producer_consumer -pthread
./producer_consumer
*/
