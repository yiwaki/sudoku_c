#include "io.h"
#include "matrix.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HORIZONTAL_LINE "+-----+-----+-----+\n"

static const char *skip_space(const char *p) {
    while (isspace((unsigned char)*p)) {
        p++;
    }
    return p;
}

static bool parse_csv_row(const char *line, bitmap_t row[MATRIX_SIZE]) {
    const char *position = line;

    for (int col = 0; col < MATRIX_SIZE; col++) {
        position = skip_space(position);

        errno = 0;
        char *end;
        long value = strtol(position, &end, 10);
        if (position == end || errno == ERANGE || value < 0 || value > 9) {
            return false;
        }
        row[col] = (bitmap_t)value;
        position = skip_space(end);
        if (col < MATRIX_SIZE - 1) {
            if (*position != ',') {
                return false;
            }
            position++;
        }
    }

    return *skip_space(position) == '\0';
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
        memcpy(*matrix, parsed, sizeof(matrix_t));
    }
    return valid;
}

void print_matrix(matrix_t *const matrix) {
    for (int row = 0; row < MATRIX_SIZE; row++) {
        if (row % SQUARE_SIZE == 0) {
            fputs(HORIZONTAL_LINE, stdout);
        }
        for (int col = 0; col < MATRIX_SIZE; col++) {
            printf("%c%u", col % SQUARE_SIZE == 0 ? '|' : ' ',
                   (unsigned)(*matrix)[row][col]);
        }
        fputs("|\n", stdout);
    }
    fputs(HORIZONTAL_LINE, stdout);
}
