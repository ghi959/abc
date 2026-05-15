#include <stdio.h>
#include <stdbool.h>

#define P 3
#define R 2

int main() {
    int allocation[P][R] = {
        {1, 0},
        {0, 1},
        {1, 1}
    };

    int request[P][R] = {
        {0, 1},
        {1, 0},
        {1, 0}
    };

    int available[R] = {0, 0};
    bool finish[P] = {false};

    int work[R];
    for (int i = 0; i < R; i++) {
        work[i] = available[i];
    }

    bool progress = true;
    while (progress) {
        progress = false;

        for (int i = 0; i < P; i++) {
            if (!finish[i]) {
                bool can_finish = true;

                for (int j = 0; j < R; j++) {
                    if (request[i][j] > work[j]) {
                        can_finish = false;
                        break;
                    }
                }

                if (can_finish) {
                    for (int j = 0; j < R; j++) {
                        work[j] += allocation[i][j];
                    }

                    finish[i] = true;
                    progress = true;
                }
            }
        }
    }

    bool deadlock = false;
    printf("Deadlock Detection Result:\n");

    for (int i = 0; i < P; i++) {
        if (!finish[i]) {
            deadlock = true;
            printf("Process P%d is involved in deadlock.\n", i);
        }
    }

    if (!deadlock) {
        printf("No deadlock detected.\n");
    }

    return 0;
}

/*
Ubuntu Run Commands:
cd Q6_Deadlock_Handling/Set_B_Deadlock_Detection
gcc deadlock_detection.c -o deadlock_detection
./deadlock_detection
*/
