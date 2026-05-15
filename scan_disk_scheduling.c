#include <stdio.h>
#include <stdlib.h>

#define N 8
#define DISK_END 199

void sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int calculate_fcfs(int requests[], int n, int head) {
    int movement = 0;

    for (int i = 0; i < n; i++) {
        movement += abs(head - requests[i]);
        head = requests[i];
    }

    return movement;
}

int main() {
    int requests[N] = {176, 79, 34, 60, 92, 11, 41, 114};
    int sorted[N];
    int head = 50;
    int total_movement = 0;

    for (int i = 0; i < N; i++) {
        sorted[i] = requests[i];
    }

    sort(sorted, N);

    printf("SCAN Disk Scheduling\n");
    printf("Initial head position: %d\n", head);
    printf("Direction: Higher tracks first\n");
    printf("Service order: ");

    int current = head;

    for (int i = 0; i < N; i++) {
        if (sorted[i] >= head) {
            printf("%d -> ", sorted[i]);
            total_movement += abs(current - sorted[i]);
            current = sorted[i];
        }
    }

    if (current != DISK_END) {
        printf("%d(end) -> ", DISK_END);
        total_movement += abs(current - DISK_END);
        current = DISK_END;
    }

    for (int i = N - 1; i >= 0; i--) {
        if (sorted[i] < head) {
            printf("%d", sorted[i]);
            total_movement += abs(current - sorted[i]);
            current = sorted[i];

            if (i != 0) {
                printf(" -> ");
            }
        }
    }

    printf("\nTotal SCAN head movement = %d tracks\n", total_movement);
    printf("Total FCFS head movement = %d tracks\n", calculate_fcfs(requests, N, head));

    return 0;
}

/*
Ubuntu Run Commands:
cd Q9_Disk_Scheduling/Set_B_SCAN_Disk_Scheduling
gcc scan_disk_scheduling.c -o scan
./scan
*/
