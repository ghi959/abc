#include <stdio.h>
#include <stdlib.h>

#define N 9
#define DISK_START 0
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

int main() {
    int requests[N] = {55, 58, 39, 18, 90, 160, 150, 38, 184};
    int sorted[N];
    int head = 100;
    int current = head;
    int total_movement = 0;

    for (int i = 0; i < N; i++) {
        sorted[i] = requests[i];
    }

    sort(sorted, N);

    printf("C-SCAN Disk Scheduling\n");
    printf("Initial head position: %d\n", head);
    printf("Direction: Lower tracks first\n");
    printf("Service order: ");

    for (int i = N - 1; i >= 0; i--) {
        if (sorted[i] <= head) {
            printf("%d -> ", sorted[i]);
            total_movement += abs(current - sorted[i]);
            current = sorted[i];
        }
    }

    if (current != DISK_START) {
        printf("%d(start) -> ", DISK_START);
        total_movement += abs(current - DISK_START);
        current = DISK_START;
    }

    printf("JUMP -> %d(end) -> ", DISK_END);
    total_movement += abs(DISK_END - DISK_START);
    current = DISK_END;

    int first_higher_printed = 0;
    for (int i = N - 1; i >= 0; i--) {
        if (sorted[i] > head) {
            if (first_higher_printed) {
                printf(" -> ");
            }

            printf("%d", sorted[i]);
            first_higher_printed = 1;

            total_movement += abs(current - sorted[i]);
            current = sorted[i];
        }
    }

    printf("\nTotal C-SCAN head movement including jump = %d tracks\n", total_movement);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q9_Disk_Scheduling/Set_C_C_SCAN_Disk_Scheduling
gcc cscan_disk_scheduling.c -o cscan
./cscan
*/
