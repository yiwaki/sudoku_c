// CSV input and console output of digit matrices (1..9, 0 = blank).

#ifndef SUDOKU_C_IO_H
#define SUDOKU_C_IO_H

#include "matrix.h"

// Read a puzzle from a CSV file of exactly 9 rows x 9 integers (0..9).
// Whitespace around values is allowed; nothing may follow the ninth row.
// Returns false and leaves `matrix` unchanged on any I/O or format error.
bool read_matrix_csv(const char *filename, matrix_t *const matrix);

// Print `matrix` to stdout with rules between the 3x3 squares.
void print_matrix(matrix_t *const matrix);

#endif // SUDOKU_C_IO_H
