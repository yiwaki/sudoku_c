#ifndef SUDOKU_C_MATRIX_H
#define SUDOKU_C_MATRIX_H

#include "bitmap.h"
#include <stdbool.h>

#define MATRIX_SIZE (9)
#define SQUARE_SIZE (3)
#define CELL_CNT (MATRIX_SIZE * MATRIX_SIZE)

typedef bitmap_t matrix_t[MATRIX_SIZE][MATRIX_SIZE];

typedef enum {
    ROW,
    COLUMN,
    SQUARE,
    BLOCK_TYPE_CNT,
} block_t;

typedef struct {
    int row;
    int col;
} address_t;

// Half-open rectangle [row_begin, row_end) x [col_begin, col_end).
typedef struct {
    int row_begin;
    int row_end;
    int col_begin;
    int col_end;
} range_t;

address_t cell_no_to_addr(int cell_no);
int addr_to_block_no(block_t block_type, address_t addr);
range_t block_range(block_t block_type, int block_no);

// Union of all cells in the given block.
bitmap_t block_union(matrix_t *const matrix, block_t block_type, int block_no);

// In-place conversion between digits (0 = blank) and candidate bitmaps.
void int_to_bitmap(matrix_t *const matrix);
void bitmap_to_int(matrix_t *const matrix);

#endif // SUDOKU_C_MATRIX_H
