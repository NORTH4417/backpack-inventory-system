/**
 * @file backpack.c
 * @author Aaron, Nathan, Gus
 * @brief Implementation of the backpack inventory save function.
 */

#include "backpack.h"
#include <stdio.h>

void saveBag(const char* filename, int nums, char** strings, int* arrOfNum) {
    FILE* fp = fopen(filename, "w"); // "w" writes the file/overwrites it
    if (fp == NULL) {
        fprintf(stderr, "Could not save bag to \"%s\"\n", filename);
        return;
    }

    fprintf(fp, "%d\n", nums); // first line: how many items
    for (int i = 0; i < nums; i++) {
        // name on its own line so names can have spaces in them
        fprintf(fp, "%s\n%d\n", strings[i], arrOfNum[i]);
    }

    fclose(fp);
    printf("\nYour bag has been saved to %s.\n", filename);
}
