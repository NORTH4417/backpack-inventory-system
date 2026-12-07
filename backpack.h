/**
 * @file backpack.h
 * @author Aaron, Nathan, Gus
 * @brief Interface for the backpack inventory functions
 */

#ifndef BACKPACK_H
#define BACKPACK_H

/**
 * @brief Saves the bag to a text file so it can be loaded next run.
 *
 * File format: the number of items on the first line, then each item its
 * name on one line and its count on the next line.
 *
 * @param filename File to write to (written or overwritten)
 * @param nums Number of items in the bag
 * @param strings Array of item names
 * @param arrOfNum Array of item counts
 */
void saveBag(const char* filename, int nums, char** strings, int* arrOfNum);

#endif
