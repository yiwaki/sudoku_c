#include "io.h"
#include "matrix.h"
#include "sudoku.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    matrix_t x;
    if (!read_matrix_csv(argv[1], &x)) {
        fprintf(stderr, "Failed to read Sudoku CSV: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    printf("Problem:\n");
    print_matrix(&x);

    struct timeval start, end;
    gettimeofday(&start, 0);

    matrix_t y;
    solve(&x, &y);

    gettimeofday(&end, 0);

    printf("Solution:\n");
    print_matrix(&y);

    printf("elapsed time: %f\n", (end.tv_usec - start.tv_usec) * 1E-9);

    return EXIT_SUCCESS;
}
