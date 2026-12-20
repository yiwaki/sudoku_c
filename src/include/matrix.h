// The 9x9 grid and the geometry of its blocks (rows, columns, squares).

#ifndef SUDOKU_C_MATRIX_H
#define SUDOKU_C_MATRIX_H

#include "bitmap.h"
#include <stdbool.h>

// Cells per side of the grid; also the number of blocks of each type.
#define MATRIX_SIZE (9)
// Cells per side of a square.
#define SQUARE_SIZE (3)
// Total number of cells in the grid.
#define CELL_CNT (MATRIX_SIZE * MATRIX_SIZE)

// Grid indexed as [row][col]. Depending on the context, each cell holds either
// a digit (0 = blank) or a candidate bitmap; see int_to_bitmap() and
// bitmap_to_int().
typedef bitmap_t matrix_t[MATRIX_SIZE][MATRIX_SIZE];

// Kinds of block, i.e. groups of nine cells that must contain each digit once.
// The values are consecutive so that they can be iterated up to BLOCK_TYPE_CNT.
typedef enum {
    ROW,
    COLUMN,
    SQUARE,
    BLOCK_TYPE_CNT, // Number of block types, not a type itself.
} block_t;

// Zero-based position of a cell.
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

// Convert a cell number (0..80, row by row) to its address.
address_t cell_no_to_addr(int cell_no);

// Number (0..8) of the block of the given type that contains `addr`.
// Returns -1 for an invalid block type.
int addr_to_block_no(block_t block_type, address_t addr);

// Cells covered by the given block (empty range for an invalid block type).
range_t block_range(block_t block_type, int block_no);

// Union (bitwise OR) of all cells in the given block of a bitmap matrix.
bitmap_t block_union(matrix_t *const matrix, block_t block_type, int block_no);

// In-place conversion between digits (0 = blank) and candidate bitmaps.
// bitmap_to_int() turns cells without exactly one candidate into 0.
void int_to_bitmap(matrix_t *const matrix);
void bitmap_to_int(matrix_t *const matrix);

#endif // SUDOKU_C_MATRIX_H
