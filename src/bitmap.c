// Bit operations on candidate sets.

#include "bitmap.h"

int popcount(bitmap_t bits) {
    int cnt = 0;
    while (bits) {
        // Clear the lowest set bit, so the loop runs once per set bit.
        bits &= (bitmap_t)(bits - 1);
        cnt++;
    }
    return cnt;
}

bool is_single_bit(bitmap_t bits) {
    // Clearing the lowest set bit of a one-bit value leaves nothing.
    return bits != 0 && (bits & (bitmap_t)(bits - 1)) == 0;
}

// `~bits + 1` is the two's complement negation; ANDing it with `bits` keeps
// only the lowest set bit.
bitmap_t lowest_bit(bitmap_t bits) { return (bitmap_t)(bits & (~bits + 1)); }

bitmap_t digit_to_bitmap(unsigned digit) {
    if (digit == 0 || digit > BITMAP_DIGIT) {
        // Nothing is known about the cell, so every digit is possible.
        return FULL_BIT;
    }
    return (bitmap_t)(1u << (digit - 1));
}

unsigned bitmap_to_digit(bitmap_t bits) {
    if (!is_single_bit(bits)) {
        // Undecided (several candidates) or contradictory (none).
        return 0;
    }
    // The digit is the one-based position of the bit.
    unsigned digit = 1;
    while (bits >>= 1) {
        digit++;
    }
    return digit;
}
