#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define N 8

int main() {
    int requests[N] = {98, 183, 37, 122, 14, 124, 65, 67};
    bool visited[N] = {false};
    int head = 53;
    int total_movement = 0;

    printf("SSTF Disk Scheduling\n");
    printf("Initial head position: %d\n", head);
    printf("Service order: ");

    for (int count = 0; count < N; count++) {
        int min_distance = INT_MAX;
        int selected = -1;

        for (int i = 0; i < N; i++) {
            if (!visited[i]) {
                int distance = abs(head - requests[i]);

                if (distance < min_distance) {
                    min_distance = distance;
                    selected = i;
                }
            }
        }

        visited[selected] = true;
        total_movement += abs(head - requests[selected]);
        head = requests[selected];

        printf("%d", head);
        if (count != N - 1) {
            printf(" -> ");
        }
    }

    printf("\nTotal head movement = %d tracks\n", total_movement);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q9_Disk_Scheduling/Set_A_SSTF_Disk_Scheduling
gcc sstf_disk_scheduling.c -o sstf
./sstf
*/
