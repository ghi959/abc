#include <stdio.h>
#include <stdbool.h>

#define P 4
#define R 2

int main() {
    int allocation[P][R] = {
        {1, 0},
        {0, 1},
        {1, 1},
        {0, 0}
    };

    int max[P][R] = {
        {2, 1},
        {1, 2},
        {2, 2},
        {1, 1}
    };

    int available[R] = {1, 1};
    int need[P][R];
    bool finish[P] = {false};
    int safe_sequence[P];
    int count = 0;

    for (int i = 0; i < P; i++) {
        for (int j = 0; j < R; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    while (count < P) {
        bool found = false;

        for (int i = 0; i < P; i++) {
            if (!finish[i]) {
                bool can_finish = true;

                for (int j = 0; j < R; j++) {
                    if (need[i][j] > available[j]) {
                        can_finish = false;
                        break;
                    }
                }

                if (can_finish) {
                    for (int j = 0; j < R; j++) {
                        available[j] += allocation[i][j];
                    }

                    safe_sequence[count++] = i;
                    finish[i] = true;
                    found = true;
                }
            }
        }

        if (!found) {
            printf("System is in deadlock or unsafe state.\n");
            return 0;
        }
    }

    printf("Safe sequence: ");
    for (int i = 0; i < P; i++) {
        printf("P%d", safe_sequence[i]);
        if (i != P - 1) {
            printf(" -> ");
        }
    }
    printf("\n");

    return 0;
}

/*
Ubuntu Run Commands:
cd Q6_Deadlock_Handling/Set_A_Bankers_Safe_Sequence
gcc bankers_safe_sequence.c -o bankers
./bankers
*/
