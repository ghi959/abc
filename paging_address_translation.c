#include <stdio.h>

#define PAGE_SIZE 4096

int main() {
    int page_table[] = {3, 1, 4};
    unsigned int virtual_addresses[] = {0x1A3F, 0x2B10};
    int n = 2;

    printf("Paging Address Translation\n\n");

    for (int i = 0; i < n; i++) {
        unsigned int virtual_address = virtual_addresses[i];
        unsigned int page_number = virtual_address / PAGE_SIZE;
        unsigned int offset = virtual_address % PAGE_SIZE;

        if (page_number >= 3) {
            printf("Virtual Address: 0x%X -> Invalid page number %u\n",
                   virtual_address, page_number);
            continue;
        }

        unsigned int frame_number = page_table[page_number];
        unsigned int physical_address = frame_number * PAGE_SIZE + offset;

        printf("Virtual Address: 0x%X\n", virtual_address);
        printf("Page Number: %u, Offset: 0x%X\n", page_number, offset);
        printf("Frame Number: %u\n", frame_number);
        printf("Physical Address: 0x%X\n\n", physical_address);
    }

    return 0;
}

/*
Ubuntu Run Commands:
cd Q10_Memory_Address_Translation/Set_A_Paging_Address_Translation
gcc paging_address_translation.c -o paging
./paging
*/
