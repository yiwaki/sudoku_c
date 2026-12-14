#include "sudoku.h"

#include <string.h>

#include "bitmap.h"
#include "matrix.h"

bool check(matrix_t *const x) {
    matrix_t work;
    memcpy(work, *x, sizeof(matrix_t));
    int_to_bitmap(&work);

    for (int row = 0; row < MATRIX_SIZE; row++) {
        for (int col = 0; col < MATRIX_SIZE; col++) {
            if (!is_single_bit(work[row][col])) {
                return false;
            }
        }
    }

    for (block_t type = ROW; type < BLOCK_TYPE_CNT; type++) {
        for (int block_no = 0; block_no < MATRIX_SIZE; block_no++) {
            if (block_union(&work, type, block_no) != FULL_BIT) {
                return false;
            }
        }
    }

    return true;
}

// Every block containing `addr` must still be able to hold all nine digits.
static bool blocks_complete_at(matrix_t *const x, address_t addr) {
    for (block_t type = ROW; type < BLOCK_TYPE_CNT; type++) {
        if (block_union(x, type, addr_to_block_no(type, addr)) != FULL_BIT) {
            return false;
        }
    }
    return true;
}

// Fix `bit` at `pivot` and remove it from every peer cell.
// Returns false when this leads to a contradiction.
static bool place(matrix_t *const x, address_t pivot, bitmap_t bit) {
    (*x)[pivot.row][pivot.col] = bit;

    for (block_t type = ROW; type < BLOCK_TYPE_CNT; type++) {
        range_t r = block_range(type, addr_to_block_no(type, pivot));
        for (int row = r.row_begin; row < r.row_end; row++) {
            for (int col = r.col_begin; col < r.col_end; col++) {
                if (row == pivot.row && col == pivot.col) {
                    continue;
                }
                (*x)[row][col] &= (bitmap_t)~bit;
                if ((*x)[row][col] == 0) {
                    return false;
                }
            }
        }
    }

    return blocks_complete_at(x, pivot);
}

// Depth-first search over cells in order, trying candidates from the lowest
// digit. On success the solved bitmap matrix is written to `y`.
static bool search(matrix_t *const x, int cell_no, matrix_t *const y) {
    if (cell_no >= CELL_CNT) {
        memcpy(y, x, sizeof(matrix_t));
        return true;
    }

    address_t addr = cell_no_to_addr(cell_no);
    bitmap_t candidates = (*x)[addr.row][addr.col];

    while (candidates) {
        bitmap_t bit = lowest_bit(candidates);
        candidates &= (bitmap_t)~bit;

        matrix_t next;
        memcpy(next, *x, sizeof(matrix_t));
        if (place(&next, addr, bit) && search(&next, cell_no + 1, y)) {
            return true;
        }
    }

    return false;
}

bool solve(matrix_t *const x, matrix_t *const y) {
    matrix_t work;
    memcpy(work, *x, sizeof(matrix_t));
    int_to_bitmap(&work);

    if (!search(&work, 0, y)) {
        return false;
    }
    bitmap_to_int(y);
    return true;
}
