#include <stdio.h>
#include <pthread.h>
#include <sched.h>

#define INCREMENTS 5000

int counter = 0;
pthread_mutex_t lock;

void *increment_without_mutex(void *arg) {
    for (int i = 0; i < INCREMENTS; i++) {
        int temp = counter;
        sched_yield();
        counter = temp + 1;
    }
    return NULL;
}

void *increment_with_mutex(void *arg) {
    for (int i = 0; i < INCREMENTS; i++) {
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;

    counter = 0;
    pthread_create(&t1, NULL, increment_without_mutex, NULL);
    pthread_create(&t2, NULL, increment_without_mutex, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Without mutex, expected 10000, got %d\n", counter);

    counter = 0;
    pthread_mutex_init(&lock, NULL);

    pthread_create(&t1, NULL, increment_with_mutex, NULL);
    pthread_create(&t2, NULL, increment_with_mutex, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("With mutex, expected 10000, got %d\n", counter);

    pthread_mutex_destroy(&lock);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q4_Multithreading/Set_B_Race_Condition_Mutex
gcc race_condition_mutex.c -o race_condition_mutex -pthread
./race_condition_mutex
*/
