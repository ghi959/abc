#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t print_mutex;
int use_mutex = 0;

void *print_headlines(void *arg) {
    char *source = (char *)arg;

    for (int i = 1; i <= 5; i++) {
        if (use_mutex) {
            pthread_mutex_lock(&print_mutex);
        }

        printf("%s headline %d\n", source, i);
        usleep(100000);

        if (use_mutex) {
            pthread_mutex_unlock(&print_mutex);
        }
    }

    return NULL;
}

void run_demo(int mutex_enabled) {
    pthread_t t1, t2, t3;

    use_mutex = mutex_enabled;

    pthread_create(&t1, NULL, print_headlines, "BBC");
    pthread_create(&t2, NULL, print_headlines, "CNN");
    pthread_create(&t3, NULL, print_headlines, "Reuters");

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
}

int main() {
    pthread_mutex_init(&print_mutex, NULL);

    printf("Interleaved output without mutex:\n");
    run_demo(0);

    printf("\nSerialized output with mutex:\n");
    run_demo(1);

    pthread_mutex_destroy(&print_mutex);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q4_Multithreading/Set_C_News_Headlines_Threads
gcc news_headlines_threads.c -o news_threads -pthread
./news_threads
*/
