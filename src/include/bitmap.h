#ifndef SUDOKU_C_BITMAP_H
#define SUDOKU_C_BITMAP_H

#define BITMAP_DIGIT (9)
#define FULL_BIT (0x01FF)

typedef unsigned short bitmap_t;

void split_single_bit(const bitmap_t bit, int *const cnt,
                      bitmap_t bits[BITMAP_DIGIT]);
int popcount(const bitmap_t bit);

#endif // SUDOKU_C_BITMAP_H
