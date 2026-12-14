#ifndef SUDOKU_C_SUDOKU_H
#define SUDOKU_C_SUDOKU_H

#include "matrix.h"

// Both take digit matrices (1..9, 0 = blank) and leave `x` unchanged.

// True when `x` is a completely and correctly filled grid.
bool check(matrix_t *const x);

// Solve `x` into `y`. Returns false (and leaves `y` unspecified) when the
// puzzle has no solution.
bool solve(matrix_t *const x, matrix_t *const y);

#endif // SUDOKU_C_SUDOKU_H
