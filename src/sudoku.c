#include "sudoku.h"

#include <stdbool.h>
#include <string.h>

#include "bitmap.h"
#include "matrix.h"

bool check(matrix_t *const x) {
    int_to_bitmap(x);

    for (int block_type = ROW; block_type < BLOCK_TYPE_CNT; block_type++) {
        for (int block_no = 0; block_no < MATRIX_SIZE; block_no++) {
            int row_range[2], col_range[2];
            block_range(block_type, block_no, row_range, col_range);

            bitmap_t bmp = 0;
            for (int row_no = row_range[0]; row_no < row_range[1]; row_no++) {
                for (int col_no = col_range[0]; col_no < col_range[1];
                     col_no++) {
                    bmp |= (*x)[row_no][col_no];

                    if (popcount((*x)[row_no][col_no]) > 1)
                        return false;
                }
            }

            if (bmp != FULL_BIT)
                return false;
        }
    }

    return true;
}

bool check_bitmap_by_addr(matrix_t *const x, const address_t *const addr) {
    for (int block_type = ROW; block_type < BLOCK_TYPE_CNT; block_type++) {
        block_t block_no = addr_to_block_no(block_type, addr);

        int row_range[2], col_range[2];
        block_range(block_type, block_no, row_range, col_range);

        bitmap_t bmp = 0;
        for (int row_no = row_range[0]; row_no < row_range[1]; row_no++) {
            for (int col_no = col_range[0]; col_no < col_range[1]; col_no++) {
                bmp |= (*x)[row_no][col_no];
            }
        }

        if (bmp != FULL_BIT)
            return false;
    }

    return true;
}

bool prune_in_blocks_including(matrix_t *const x, const address_t *const pivot,
                               const bitmap_t bit) {
    for (int block_type = ROW; block_type < BLOCK_TYPE_CNT; block_type++) {
        int block_no = addr_to_block_no(block_type, pivot);

        int row_range[2], col_range[2];
        block_range(block_type, block_no, row_range, col_range);

        for (int row_no = row_range[0]; row_no < row_range[1]; row_no++) {
            for (int col_no = col_range[0]; col_no < col_range[1]; col_no++) {
                if (row_no == pivot->row && col_no == pivot->col) {
                    (*x)[row_no][col_no] = bit;
                    continue;
                }

                (*x)[row_no][col_no] &= (~bit);

                if ((*x)[row_no][col_no] == 0)
                    return false;
            }
        }
    }

    return check_bitmap_by_addr(x, pivot);
}

bool sudoku_solver(matrix_t *const x, int cell_no, matrix_t *const y) {
    if (cell_no >= MATRIX_SIZE * MATRIX_SIZE) {
        memcpy(y, x, sizeof(matrix_t));
        return true;
    }

    address_t addr;
    cell_no_to_addr(cell_no, &addr);

    int bit_cnt;
    bitmap_t bits[BITMAP_DIGIT];
    split_single_bit((*x)[addr.row][addr.col], &bit_cnt, bits);

    for (int i = 0; i < bit_cnt; i++) {
        memcpy(y, x, sizeof(matrix_t));
        if (!prune_in_blocks_including(y, &addr, bits[i]))
            continue;

        matrix_t work;
        if (sudoku_solver(y, cell_no + 1, &work)) {
            memcpy(y, work, sizeof(matrix_t));
            return true;
        }
    }

    return false;
}

bool solve(matrix_t *const x, matrix_t *const y) {
    int_to_bitmap(x);
    bool result = sudoku_solver(x, 0, y);
    bitmap_to_int(y);
    return result;
}
