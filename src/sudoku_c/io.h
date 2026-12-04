#ifndef SUDOKU_C_IO_H
#define SUDOKU_C_IO_H

#include "matrix.h"

bool read_matrix_csv(const char *filename, matrix_t *const matrix);
void print_matrix(const matrix_t *const matrix);

#endif // SUDOKU_C_IO_H
