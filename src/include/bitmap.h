#ifndef SUDOKU_C_BITMAP_H
#define SUDOKU_C_BITMAP_H

#include <stdbool.h>

// A cell is represented as a set of candidate digits:
// bit (d - 1) is set when digit d (1..9) is still possible.
#define BITMAP_DIGIT (9)
#define FULL_BIT (0x01FF)

typedef unsigned short bitmap_t;

// Number of set bits (= number of candidates).
int popcount(bitmap_t bits);

// True when exactly one candidate remains.
bool is_single_bit(bitmap_t bits);

// Lowest set bit of `bits` (0 when `bits` is 0).
bitmap_t lowest_bit(bitmap_t bits);

// Digit 1..9 -> single bit, 0 (blank) -> FULL_BIT.
bitmap_t digit_to_bitmap(unsigned digit);

// Single bit -> digit 1..9, anything else -> 0.
unsigned bitmap_to_digit(bitmap_t bits);

#endif // SUDOKU_C_BITMAP_H
