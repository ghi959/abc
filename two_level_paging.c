#include <stdio.h>

#define PAGE_SIZE 4096

int main() {
    unsigned int virtual_address = 0x00403004;

    unsigned int l1_index = (virtual_address >> 22) & 0x3FF;
    unsigned int l2_index = (virtual_address >> 12) & 0x3FF;
    unsigned int offset = virtual_address & 0xFFF;

    int l1_table[1024];
    int l2_table[1024];

    for (int i = 0; i < 1024; i++) {
        l1_table[i] = -1;
        l2_table[i] = -1;
    }

    l1_table[1] = 5000;
    l2_table[3] = 7;

    printf("Two-Level Page Table Address Translation\n\n");
    printf("Virtual Address = 0x%08X\n", virtual_address);
    printf("L1 index = %u\n", l1_index);
    printf("L2 index = %u\n", l2_index);
    printf("Offset = %u\n", offset);

    if (l1_table[l1_index] == -1) {
        printf("Invalid L1 entry. Page fault.\n");
        return 0;
    }

    printf("L1[%u] points to L2 table base = %d\n", l1_index, l1_table[l1_index]);

    if (l2_table[l2_index] == -1) {
        printf("Invalid L2 entry. Page fault.\n");
        return 0;
    }

    int frame = l2_table[l2_index];
    unsigned int physical_address = frame * PAGE_SIZE + offset;

    printf("L2[%u] gives frame number = %d\n", l2_index, frame);
    printf("Physical Address = %d decimal = 0x%X hex\n",
           physical_address, physical_address);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q10_Memory_Address_Translation/Set_C_Two_Level_Paging
gcc two_level_paging.c -o two_level_paging
./two_level_paging
*/
