#include "bitmap.h"

int popcount(bitmap_t bits) {
    int cnt = 0;
    while (bits) {
        bits &= (bitmap_t)(bits - 1);
        cnt++;
    }
    return cnt;
}

bool is_single_bit(bitmap_t bits) {
    return bits != 0 && (bits & (bitmap_t)(bits - 1)) == 0;
}

bitmap_t lowest_bit(bitmap_t bits) { return (bitmap_t)(bits & (~bits + 1)); }

bitmap_t digit_to_bitmap(unsigned digit) {
    if (digit == 0 || digit > BITMAP_DIGIT) {
        return FULL_BIT;
    }
    return (bitmap_t)(1u << (digit - 1));
}

unsigned bitmap_to_digit(bitmap_t bits) {
    if (!is_single_bit(bits)) {
        return 0;
    }
    unsigned digit = 1;
    while (bits >>= 1) {
        digit++;
    }
    return digit;
}
