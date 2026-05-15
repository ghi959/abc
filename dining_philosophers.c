#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define N 3

pthread_mutex_t forks[N];

void *philosopher(void *arg) {
    int id = *(int *)arg;
    int left = id;
    int right = (id + 1) % N;

    printf("Philosopher %d is thinking.\n", id);

    if (id == N - 1) {
        pthread_mutex_lock(&forks[right]);
        printf("Philosopher %d picked right fork %d.\n", id, right);

        pthread_mutex_lock(&forks[left]);
        printf("Philosopher %d picked left fork %d.\n", id, left);
    } else {
        pthread_mutex_lock(&forks[left]);
        printf("Philosopher %d picked left fork %d.\n", id, left);

        pthread_mutex_lock(&forks[right]);
        printf("Philosopher %d picked right fork %d.\n", id, right);
    }

    printf("Philosopher %d is eating.\n", id);
    sleep(1);

    pthread_mutex_unlock(&forks[left]);
    pthread_mutex_unlock(&forks[right]);

    printf("Philosopher %d put down forks and finished eating.\n", id);

    return NULL;
}

int main() {
    pthread_t philosophers[N];
    int ids[N];

    for (int i = 0; i < N; i++) {
        pthread_mutex_init(&forks[i], NULL);
    }

    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&philosophers[i], NULL, philosopher, &ids[i]);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(philosophers[i], NULL);
    }

    for (int i = 0; i < N; i++) {
        pthread_mutex_destroy(&forks[i]);
    }

    printf("All philosophers ate at least once. Deadlock prevented.\n");

    return 0;
}

/*
Ubuntu Run Commands:
cd Q8_IPC_Classical_Problems/Set_B_Dining_Philosophers
gcc dining_philosophers.c -o dining_philosophers -pthread
./dining_philosophers
*/
