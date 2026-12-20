// Grid geometry and conversion between digits and candidate bitmaps.

#include "matrix.h"

// Matrix of                     Block No. of each block type
// Cell No.                      Row          Column       Square
// +--------------------------+  +---------+  +---------+  +---------+
// | 0  1  2  3  4  5  6  7  8|  |000000000|  |012345678|  |000111222|
// | 9 10 11 12 13 14 15 16 17|  |111111111|  |012345678|  |000111222|
// |18 19 20 21 22 23 24 25 26|  |222222222|  |012345678|  |000111222|
// |27 28 29 30 31 32 33 34 35|  |333333333|  |012345678|  |333444555|
// |36 37 38 39 40 41 42 43 44|  |444444444|  |012345678|  |333444555|
// |45 46 47 48 49 50 51 52 53|  |555555555|  |012345678|  |333444555|
// |54 55 56 57 58 59 60 61 62|  |666666666|  |012345678|  |666777888|
// |63 64 65 66 67 68 69 70 71|  |777777777|  |012345678|  |666777888|
// |72 73 74 75 76 77 78 79 80|  |888888888|  |012345678|  |666777888|
// +--------------------------+  +---------+  +---------+  +---------+
//
// Address on Matrix: (Row, Column)

address_t cell_no_to_addr(int cell_no) {
    return (address_t){.row = cell_no / MATRIX_SIZE,
                       .col = cell_no % MATRIX_SIZE};
}

int addr_to_block_no(block_t block_type, address_t addr) {
    switch (block_type) {
    case ROW:
        return addr.row;
    case COLUMN:
        return addr.col;
    case SQUARE:
        // Integer division first rounds the row down to its band of squares.
        return addr.row / SQUARE_SIZE * SQUARE_SIZE + addr.col / SQUARE_SIZE;
    default:
        return -1;
    }
}

range_t block_range(block_t block_type, int block_no) {
    switch (block_type) {
    case ROW:
        return (range_t){block_no, block_no + 1, 0, MATRIX_SIZE};
    case COLUMN:
        return (range_t){0, MATRIX_SIZE, block_no, block_no + 1};
    case SQUARE: {
        // Top-left cell of the square.
        int row = block_no / SQUARE_SIZE * SQUARE_SIZE;
        int col = block_no % SQUARE_SIZE * SQUARE_SIZE;
        return (range_t){row, row + SQUARE_SIZE, col, col + SQUARE_SIZE};
    }
    default:
        return (range_t){0, 0, 0, 0};
    }
}

bitmap_t block_union(matrix_t *const matrix, block_t block_type, int block_no) {
    range_t r = block_range(block_type, block_no);
    bitmap_t bits = 0;
    for (int row = r.row_begin; row < r.row_end; row++) {
        for (int col = r.col_begin; col < r.col_end; col++) {
            bits |= (*matrix)[row][col];
        }
    }
    return bits;
}

void int_to_bitmap(matrix_t *const matrix) {
    for (int row = 0; row < MATRIX_SIZE; row++) {
        for (int col = 0; col < MATRIX_SIZE; col++) {
            (*matrix)[row][col] = digit_to_bitmap((*matrix)[row][col]);
        }
    }
}

void bitmap_to_int(matrix_t *const matrix) {
    for (int row = 0; row < MATRIX_SIZE; row++) {
        for (int col = 0; col < MATRIX_SIZE; col++) {
            (*matrix)[row][col] =
                (bitmap_t)bitmap_to_digit((*matrix)[row][col]);
        }
    }
}
