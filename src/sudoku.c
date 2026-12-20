// Sudoku solver: depth-first search with constraint propagation.
//
// Each cell is a bitmap of its remaining candidates. Placing a digit removes it
// from all peers (the other cells in the same row, column and square), and a
// branch is abandoned as soon as a contradiction appears.

#include "sudoku.h"

#include <string.h>

#include "bitmap.h"
#include "matrix.h"

bool check(matrix_t *const x) {
    matrix_t work;
    memcpy(work, *x, sizeof(matrix_t));
    int_to_bitmap(&work);

    // Every cell must be filled. Blank and out-of-range cells were converted
    // to FULL_BIT and fail here.
    for (int row = 0; row < MATRIX_SIZE; row++) {
        for (int col = 0; col < MATRIX_SIZE; col++) {
            if (!is_single_bit(work[row][col])) {
                return false;
            }
        }
    }

    // Nine single-bit cells cover all nine digits only without duplicates.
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
// Returns false when some digit has no possible cell left in one of them.
static bool blocks_complete_at(matrix_t *const x, address_t addr) {
    for (block_t type = ROW; type < BLOCK_TYPE_CNT; type++) {
        if (block_union(x, type, addr_to_block_no(type, addr)) != FULL_BIT) {
            return false;
        }
    }
    return true;
}

// Fix `bit` at `pivot` and remove it from every peer cell.
// Returns false when this leads to a contradiction; `x` is then left partially
// updated. Only the blocks of `pivot` are checked for completeness, so a
// contradiction elsewhere may go unnoticed until a later placement.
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
                // A peer without candidates can never be filled.
                if ((*x)[row][col] == 0) {
                    return false;
                }
            }
        }
    }

    return blocks_complete_at(x, pivot);
}

// Depth-first search over cells in order, trying candidates from the lowest
// digit. Given cells have a single candidate and need no special treatment.
// On success the solved bitmap matrix is written to `y`.
static bool search(matrix_t *const x, int cell_no, matrix_t *const y) {
    // All cells have been placed without contradiction.
    if (cell_no >= CELL_CNT) {
        memcpy(y, x, sizeof(matrix_t));
        return true;
    }

    address_t addr = cell_no_to_addr(cell_no);
    bitmap_t candidates = (*x)[addr.row][addr.col];

    while (candidates) {
        // Take the next candidate out of the set.
        bitmap_t bit = lowest_bit(candidates);
        candidates &= (bitmap_t)~bit;

        // Work on a copy so that backtracking needs no undo step.
        matrix_t next;
        memcpy(next, *x, sizeof(matrix_t));
        if (place(&next, addr, bit) && search(&next, cell_no + 1, y)) {
            return true;
        }
    }

    // No candidate works: an earlier placement must be wrong.
    return false;
}

bool solve(matrix_t *const x, matrix_t *const y) {
    matrix_t work;
    memcpy(work, *x, sizeof(matrix_t));
    int_to_bitmap(&work);

    // `y` receives bitmaps and is converted back to digits below.
    if (!search(&work, 0, y)) {
        return false;
    }
    bitmap_to_int(y);
    return true;
}
