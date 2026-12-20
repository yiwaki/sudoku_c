// Command-line front end: solve the puzzle in a CSV file and print the result.

#include "io.h"
#include "matrix.h"
#include "sudoku.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Current wall-clock time in seconds, used to measure the solving time.
static double now_sec(void) {
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

// Usage: sudoku <csv-file>
// Exits with EXIT_FAILURE on bad usage, unreadable input or no solution.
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

    // Time the solver only, excluding file input and printing.
    double start = now_sec();
    matrix_t y;
    bool solved = solve(&x, &y);
    double elapsed = now_sec() - start;

    if (!solved) {
        fprintf(stderr, "No solution found\n");
        return EXIT_FAILURE;
    }

    printf("Solution:\n");
    print_matrix(&y);
    printf("elapsed time: %f\n", elapsed);

    return EXIT_SUCCESS;
}
