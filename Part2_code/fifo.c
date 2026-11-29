#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if (argc != 4) {
    printf("Usage: ./fifo no_phys_pages page_size filename\n");
    return 1; //kontrollerar att användaren skickar rätt antal argument.
    }
    int numPages = atoi(argv[1]);
    int pageSize = atoi(argv[2]);
    char *filename = argv[3];

    if (numPages <= 0 || pageSize <= 0) {
    printf("Invalid number of pages or page size!\n");
    return 1;
    }

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
    printf("Could not open file!\n");
    return 1;
    }
    unsigned long address;
    unsigned long pageNumber;
    unsigned long frames[numPages];
    int pageFaults = 0;
    int next = 0;
    int usedFrames = 0;
    while (fscanf(file, "%lu", &address) == 1) {
    pageNumber = address / pageSize;

    int found = 0;
    for (int i = 0; i < usedFrames; i++) {
        if (frames[i] == pageNumber) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
    pageFaults++;
    frames[next] = pageNumber;
    next = (next + 1) % numPages;

    if (usedFrames < numPages) {
        usedFrames++;
    }
}
    
}
    fclose(file);
    printf("Result: %d page faults.\n", pageFaults);
    return 0;
} 