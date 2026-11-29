#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if (argc != 4) {
    printf("Usage: ./optimal no_phys_pages page_size filename\n");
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
    unsigned long pages[100000];
    int totalPages = 0;
    unsigned long frames[numPages];
    int pageFaults = 0;
    int usedFrames = 0;

    while (totalPages < 100000 &&
       fscanf(file, "%lu", &address) == 1) {
    pages[totalPages] = address / pageSize;
    totalPages++;
    }
    for (int pos = 0; pos < totalPages; pos++) {
    pageNumber = pages[pos];
    
    int found = 0;
    for (int i = 0; i < usedFrames; i++) {
        if (frames[i] == pageNumber) {
        found = 1;
        break;
}
    }
    if (found == 0) {
    pageFaults++;

    if (usedFrames < numPages) {
        frames[usedFrames] = pageNumber;
        usedFrames++;
    }
    else {
    int victim = 0;
    int farthest = -1;

    for (int i = 0; i < numPages; i++) {
        int j;

        for (j = pos + 1; j < totalPages; j++) {
            if (frames[i] == pages[j]) {
                break;
            }
        }

        if (j > farthest) {
            farthest = j;
            victim = i;
    }
    }
    frames[victim] = pageNumber;
}
}
    
}
    fclose(file);
    printf("Result: %d page faults.\n", pageFaults);
    return 0;
} 