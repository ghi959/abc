#include <stdio.h>

#define SEGMENTS 3
#define REQUESTS 3

typedef struct {
    char name[20];
    int base;
    int limit;
} Segment;

typedef struct {
    int segment_number;
    int offset;
} Request;

int main() {
    Segment segments[SEGMENTS] = {
        {"Code", 1000, 400},
        {"Data", 2000, 500},
        {"Stack", 3000, 300}
    };

    Request requests[REQUESTS] = {
        {0, 200},
        {1, 600},
        {2, 150}
    };

    printf("Segmentation Address Translation\n\n");

    for (int i = 0; i < REQUESTS; i++) {
        int seg = requests[i].segment_number;
        int offset = requests[i].offset;

        printf("Request: Segment %d (%s), Offset %d\n",
               seg, segments[seg].name, offset);

        if (seg < 0 || seg >= SEGMENTS) {
            printf("Result: Segmentation fault. Invalid segment number.\n\n");
            continue;
        }

        if (offset >= segments[seg].limit) {
            printf("Result: Segmentation fault. Offset %d exceeds limit %d.\n\n",
                   offset, segments[seg].limit);
        } else {
            int physical_address = segments[seg].base + offset;
            printf("Result: Physical Address = %d\n\n", physical_address);
        }
    }

    return 0;
}

/*
Ubuntu Run Commands:
cd Q10_Memory_Address_Translation/Set_B_Segmentation_Address_Translation
gcc segmentation_translation.c -o segmentation
./segmentation
*/
