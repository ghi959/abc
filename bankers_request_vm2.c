#include <stdio.h>
#include <stdbool.h>

#define P 4
#define R 3

bool is_safe(int allocation[P][R], int need[P][R], int available[R], int safe_sequence[P]) {
    bool finish[P] = {false};
    int work[R];
    int count = 0;

    for (int i = 0; i < R; i++) {
        work[i] = available[i];
    }

    while (count < P) {
        bool found = false;

        for (int i = 0; i < P; i++) {
            if (!finish[i]) {
                bool can_finish = true;

                for (int j = 0; j < R; j++) {
                    if (need[i][j] > work[j]) {
                        can_finish = false;
                        break;
                    }
                }

                if (can_finish) {
                    for (int j = 0; j < R; j++) {
                        work[j] += allocation[i][j];
                    }

                    safe_sequence[count++] = i;
                    finish[i] = true;
                    found = true;
                }
            }
        }

        if (!found) {
            return false;
        }
    }

    return true;
}

int main() {
    int allocation[P][R] = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1}
    };

    int max[P][R] = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {4, 2, 2}
    };

    int available[R] = {3, 3, 2};
    int request[R] = {1, 0, 2};
    int vm = 1;
    int need[P][R];
    int safe_sequence[P];

    for (int i = 0; i < P; i++) {
        for (int j = 0; j < R; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    printf("VM2 request: (%d, %d, %d)\n", request[0], request[1], request[2]);

    for (int j = 0; j < R; j++) {
        if (request[j] > need[vm][j]) {
            printf("Request denied because it exceeds VM2 need.\n");
            return 0;
        }

        if (request[j] > available[j]) {
            printf("Request denied because resources are not available.\n");
            return 0;
        }
    }

    for (int j = 0; j < R; j++) {
        available[j] -= request[j];
        allocation[vm][j] += request[j];
        need[vm][j] -= request[j];
    }

    if (is_safe(allocation, need, available, safe_sequence)) {
        printf("Request granted. System remains safe.\n");
        printf("Safe sequence: ");

        for (int i = 0; i < P; i++) {
            printf("VM%d", safe_sequence[i] + 1);
            if (i != P - 1) {
                printf(" -> ");
            }
        }
        printf("\n");
    } else {
        printf("Request denied. Granting it would make the system unsafe.\n");
    }

    return 0;
}

/*
Ubuntu Run Commands:
cd Q6_Deadlock_Handling/Set_C_Bankers_Request_VM2
gcc bankers_request_vm2.c -o bankers_request
./bankers_request
*/
