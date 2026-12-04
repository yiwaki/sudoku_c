#include "io.h"
#include "matrix.h"

#include <ctype.h>
#include <errno.h>
#include <fileapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HORIZONTAL_LINE "+-----+-----+-----+\n"

static bool parse_csv_row(char *line, bitmap_t row[MATRIX_SIZE]) {
    char *position = line;

    for (int col = 0; col < MATRIX_SIZE; col++) {
        while (isspace((unsigned char)*position)) {
            position++;
        }

        errno = 0;
        char *end;
        long value = strtol(position, &end, 10);
        if (position == end || errno == ERANGE || value < 0 || value > 9) {
            return false;
        }
        row[col] = (bitmap_t)value;
        position = end;

        while (isspace((unsigned char)*position)) {
            position++;
        }
        if (col < MATRIX_SIZE - 1) {
            if (*position != ',') {
                return false;
            }
            position++;
        }
    }

    while (isspace((unsigned char)*position)) {
        position++;
    }
    return *position == '\0';
}

bool read_matrix_csv(const char *filename, matrix_t *const matrix) {
    if (filename == NULL || matrix == NULL) {
        return false;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return false;
    }

    matrix_t parsed;
    char line[256];
    bool valid = true;
    for (int row = 0; row < MATRIX_SIZE; row++) {
        if (fgets(line, sizeof(line), file) == NULL ||
            (strchr(line, '\n') == NULL && !feof(file)) ||
            !parse_csv_row(line, parsed[row])) {
            valid = false;
            break;
        }
    }

    if (valid && fgetc(file) != EOF) {
        valid = false;
    }
    if (ferror(file)) {
        valid = false;
    }
    if (fclose(file) != 0) {
        valid = false;
    }
    if (valid) {
        for (int row = 0; row < MATRIX_SIZE; row++) {
            for (int col = 0; col < MATRIX_SIZE; col++) {
                (*matrix)[row][col] = parsed[row][col];
            }
        }
    }
    return valid;
}

void print_matrix(const matrix_t *const matrix) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        if (i % 3 == 0) {
            printf(HORIZONTAL_LINE);
        }
        for (int j = 0; j < MATRIX_SIZE; j++) {
            if (j % 3 == 0) {
                printf("|%u", (*matrix)[i][j]);
            } else {
                printf(" %u", (*matrix)[i][j]);
            }
        }
        printf("|\n");
    }
    printf(HORIZONTAL_LINE);
}
