#include <stdio.h>

#define N 5

typedef struct {
    int pid;
    int burst;
    int priority;
    int waiting;
    int turnaround;
    int completion;
} Process;

int main() {
    Process p[N] = {
        {1, 4, 2, 0, 0, 0},
        {2, 3, 1, 0, 0, 0},
        {3, 5, 3, 0, 0, 0},
        {4, 1, 1, 0, 0, 0},
        {5, 2, 4, 0, 0, 0}
    };

    int current_time = 0;
    float total_waiting = 0, total_turnaround = 0;

    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (p[j].priority > p[j + 1].priority) {
                Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    printf("Priority Scheduling (Non-Preemptive)\n");
    printf("Lower priority number means higher priority.\n\n");

    for (int i = 0; i < N; i++) {
        p[i].waiting = current_time;
        p[i].completion = current_time + p[i].burst;
        p[i].turnaround = p[i].completion;
        current_time = p[i].completion;

        total_waiting += p[i].waiting;
        total_turnaround += p[i].turnaround;
    }

    printf("Execution Order: ");
    for (int i = 0; i < N; i++) {
        printf("P%d", p[i].pid);
        if (i != N - 1) {
            printf(" -> ");
        }
    }
    printf("\n\n");

    printf("Process\tBurst\tPriority\tWaiting\tTurnaround\tCompletion\n");
    for (int i = 0; i < N; i++) {
        printf("P%d\t%d\t%d\t\t%d\t%d\t\t%d\n",
               p[i].pid, p[i].burst, p[i].priority,
               p[i].waiting, p[i].turnaround, p[i].completion);
    }

    printf("\nAverage Waiting Time = %.2f\n", total_waiting / N);
    printf("Average Turnaround Time = %.2f\n", total_turnaround / N);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q5_CPU_Scheduling/Set_B_Priority_Scheduling
gcc priority_scheduling.c -o priority
./priority
*/
