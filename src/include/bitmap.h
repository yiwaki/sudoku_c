// Candidate sets for a single Sudoku cell, stored as 9-bit bitmaps.

#ifndef SUDOKU_C_BITMAP_H
#define SUDOKU_C_BITMAP_H

#include <stdbool.h>

// A cell is represented as a set of candidate digits:
// bit (d - 1) is set when digit d (1..9) is still possible.

// Number of digits, i.e. the number of bits in use.
#define BITMAP_DIGIT (9)
// All nine candidates present.
#define FULL_BIT (0x01FF)

// Must stay 16 bits wide: bridge.cpp copies matrices to uint16 NumPy arrays.
typedef unsigned short bitmap_t;

// Number of set bits (= number of candidates).
int popcount(bitmap_t bits);

// True when exactly one candidate remains.
bool is_single_bit(bitmap_t bits);

// Lowest set bit of `bits` (0 when `bits` is 0).
bitmap_t lowest_bit(bitmap_t bits);

// Digit 1..9 -> single bit, 0 (blank) or out of range -> FULL_BIT.
bitmap_t digit_to_bitmap(unsigned digit);

// Single bit -> digit 1..9, anything else -> 0.
unsigned bitmap_to_digit(bitmap_t bits);

#endif // SUDOKU_C_BITMAP_H
