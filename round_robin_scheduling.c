#include <stdio.h>

#define N 4
#define QUANTUM 3

int main() {
    int process[N] = {1, 2, 3, 4};
    int burst[N] = {10, 4, 6, 3};
    int remaining[N];
    int completion[N] = {0};
    int time = 0;
    int completed = 0;
    float total_turnaround = 0;

    for (int i = 0; i < N; i++) {
        remaining[i] = burst[i];
    }

    printf("Round Robin Scheduling, Quantum = %d ms\n", QUANTUM);
    printf("Execution Order: ");

    while (completed < N) {
        for (int i = 0; i < N; i++) {
            if (remaining[i] > 0) {
                printf("J%d ", process[i]);

                if (remaining[i] > QUANTUM) {
                    time += QUANTUM;
                    remaining[i] -= QUANTUM;
                } else {
                    time += remaining[i];
                    remaining[i] = 0;
                    completion[i] = time;
                    completed++;
                }
            }
        }
    }

    printf("\n\nJob\tBurst\tCompletion\tTurnaround\n");
    int first_finished = 0;

    for (int i = 0; i < N; i++) {
        int turnaround = completion[i];
        total_turnaround += turnaround;

        if (completion[i] < completion[first_finished]) {
            first_finished = i;
        }

        printf("J%d\t%d\t%d\t\t%d\n",
               process[i], burst[i], completion[i], turnaround);
    }

    printf("\nJob finishing first: J%d at time %d ms\n",
           process[first_finished], completion[first_finished]);
    printf("Average Turnaround Time = %.2f ms\n", total_turnaround / N);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q5_CPU_Scheduling/Set_C_Round_Robin_Scheduling
gcc round_robin_scheduling.c -o round_robin
./round_robin
*/
