#include <stdio.h>

#define N 5

int main() {
    int process[N] = {1, 2, 3, 4, 5};
    int arrival[N] = {0, 1, 2, 3, 4};
    int burst[N] = {6, 4, 2, 3, 1};
    int waiting[N], turnaround[N], completion[N];
    int current_time = 0;
    float total_waiting = 0, total_turnaround = 0;

    printf("FCFS Scheduling\n\n");

    for (int i = 0; i < N; i++) {
        if (current_time < arrival[i]) {
            current_time = arrival[i];
        }

        waiting[i] = current_time - arrival[i];
        completion[i] = current_time + burst[i];
        turnaround[i] = completion[i] - arrival[i];

        current_time = completion[i];

        total_waiting += waiting[i];
        total_turnaround += turnaround[i];
    }

    printf("Gantt Chart:\n");
    for (int i = 0; i < N; i++) {
        printf("|--P%d--", process[i]);
    }
    printf("|\n");

    printf("0");
    for (int i = 0; i < N; i++) {
        printf("      %d", completion[i]);
    }
    printf("\n\n");

    printf("Process\tArrival\tBurst\tWaiting\tTurnaround\tCompletion\n");
    for (int i = 0; i < N; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t\t%d\n",
               process[i], arrival[i], burst[i], waiting[i], turnaround[i], completion[i]);
    }

    printf("\nAverage Waiting Time = %.2f\n", total_waiting / N);
    printf("Average Turnaround Time = %.2f\n", total_turnaround / N);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q5_CPU_Scheduling/Set_A_FCFS_Scheduling
gcc fcfs_scheduling.c -o fcfs
./fcfs
*/
