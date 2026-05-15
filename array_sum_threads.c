#include <stdio.h>
#include <pthread.h>

#define SIZE 100
#define THREADS 4
#define PART_SIZE 25

int arr[SIZE];
int partial_sum[THREADS];

void *calculate_sum(void *arg) {
    int thread_id = *(int *)arg;
    int start = thread_id * PART_SIZE;
    int end = start + PART_SIZE;

    partial_sum[thread_id] = 0;

    for (int i = start; i < end; i++) {
        partial_sum[thread_id] += arr[i];
    }

    printf("Thread %d calculated sum from index %d to %d = %d\n",
           thread_id + 1, start, end - 1, partial_sum[thread_id]);

    return NULL;
}

int main() {
    pthread_t threads[THREADS];
    int thread_ids[THREADS];
    int total_sum = 0;

    for (int i = 0; i < SIZE; i++) {
        arr[i] = i + 1;
    }

    for (int i = 0; i < THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, calculate_sum, &thread_ids[i]);
    }

    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += partial_sum[i];
    }

    printf("\nTotal sum of 100 transactions = %d\n", total_sum);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q4_Multithreading/Set_A_Array_Sum_Threads
gcc array_sum_threads.c -o array_sum_threads -pthread
./array_sum_threads
*/
