/**
 * @file main.c
 * @author Aaron, Nathan, Gus
 * @brief Entry point for the backpack inventory program. For compilation, in
 * the terminal do "make", and then do "./backpack" to run.
 * @version 0.1
 * @date 2026-11-01
 *
 * @copyright Copyright (c) 2026
 *
 */

#include "backpack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 4096    // buffer size for dynamic memory
#define SAVE_FILE "bag.txt" // file bag is saved to between runs

// https://youtu.be/_wWfHRbzdX4?si=UhH2N2dN34yowL2S
// Used this video to get the formula for random numbers within a certain range
// and for how to use srand()

/**
 * @brief Runs the backpack program.
 *
 * Shows an empty backpack and then asks whether the user is in a rush. If so a
 * random backpack is generated and shown. Otherwise it shows a random messy
 * backpack is shown and the user can add or remove items until they quit.
 *
 * @return 0 on normal exit.
 */

int main(void) {
    // setting up our variables and prompting the user for their array size
    int nums;
    char** strings;
    int* arrOfNum;
    int userIntInput;
    char buffer[BUFFER_SIZE];
    int c; // character that's read while skipping to next line

    FILE* fp = fopen(SAVE_FILE, "r"); // NULL if no save file exists
    // if file exists, reads from the save file
    if (fp != NULL) {
        fscanf(fp, "%d", &nums);
        while ((c = fgetc(fp)) != '\n' && c != EOF)
            ; // skip the rest of the line, stop at end of file

        strings = malloc(nums * sizeof(char*));
        arrOfNum = malloc(nums * sizeof(int));

        for (int i = 0; i < nums; i++) {
            fgets(buffer, BUFFER_SIZE, fp);          // read the name line
            buffer[strcspn(buffer, "\n")] = '\0';    // cut off the newline
            strings[i] = malloc(strlen(buffer) + 1); // +1 for the '\0'
            strcpy(strings[i], buffer);

            fscanf(fp, "%d", &arrOfNum[i]); // read the count line
            while ((c = fgetc(fp)) != '\n' && c != EOF)
                ; // skip to the next line, stop at end of file
        }
        fclose(fp);
        printf("Welcome back! Your bag was loaded from %s.\n", SAVE_FILE);
    } else {

        printf(
            "Enter a number of different items you would like to put in your "
            "bag: "
        );
        scanf("%d", &nums);

        // https://www.youtube.com/watch?v=4_2BEgOFd0E
        // used this video as a blueprint for this and to figure out dynamically
        // allocated arrays of strings
        strings = malloc(nums * sizeof(char*));
        int length = 0;

        while (getchar() != '\n')
            ;

        printf("\n");
        for (int i = 0; i < nums; i++) {
            printf("Enter item %d: ", i + 1);
            fgets(buffer, BUFFER_SIZE, stdin);
            length = strlen(buffer);
            buffer[length - 1] = '\0';
            strings[i] = malloc(length * sizeof(char));
            strcpy(strings[i], buffer);
        }

        arrOfNum = malloc(nums * sizeof(int));
        for (int i = 0; i < nums; i++) {
            printf("Enter the number of items you want for each item: ");
            scanf("%d", &userIntInput);
            arrOfNum[i] = userIntInput;
        }
    }

    printf("\nResulting bag contents:\n\n");
    for (int i = 0; i < nums; i++) {
        printf("There are %d %ss\n", arrOfNum[i], strings[i]);
    }
    // save bag before freeing up memory
    saveBag(SAVE_FILE, nums, strings, arrOfNum);

    // free up memory
    for (int i = 0; i < nums; i++) {
        free(strings[i]); // each name first
    }
    free(strings);  // then the array of name pointers
    free(arrOfNum); // and the array of counts

    /*
    srand(time(NULL));
    char userChoice;
    int loopConditional = 1; // initialize conditional variable
    char userInputEmptyingBackpack;
    char randomBackpack;
    //

    printf("Hello! You can see your empty backpack below.\n");


    printf(
        "Follow the instructions to add or remove items and get ready for the "
        "day!\n\n"
    );

    viewInventory(); // shows user empty backpack before getting started
    printf("\n");



    printf(
        "Are you in a rush this morning?(throw random items in backpack and "
        "leave)[y/n]\n"
    );
    scanf(" %c", &userChoice);


    if (userChoice == 'y') {
        randomBackpackForTheDay();
        viewInventory();
    } else if (userChoice == 'n') {
        printf(
            "Your backpack is kind of messy and still has some items in it "
            "from yesterday\n"
        );
        randomBackpackForTheDay();
        viewInventory();
        while (1) {
            loopConditional = userBackpackInput();
            if (loopConditional == 1) {
                continue;
            } else {
                printf(
                    "Would you like to clear your backpack and start over?[y/n]"
                );
                scanf(" %c", &userInputEmptyingBackpack);

                if (userInputEmptyingBackpack == 'y') {
                    emptyBackpack();
                    viewInventory();
                    continue;
                } else if (userInputEmptyingBackpack == 'n') {
                    viewInventory();
                    break;
                } else {
                    printf("Enter a valid input please!");
                }
            }
        }
    }*/
    return 0;
}
