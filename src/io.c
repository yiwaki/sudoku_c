// CSV input and console output of digit matrices.

#include "io.h"
#include "matrix.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Rule printed above, between and below the 3x3 squares.
#define HORIZONTAL_LINE "+-----+-----+-----+\n"

// Return the first non-space character at or after `p`.
static const char *skip_space(const char *p) {
    // The cast is required: isspace() is undefined for negative char values.
    while (isspace((unsigned char)*p)) {
        p++;
    }
    return p;
}

// Parse one line of nine comma-separated integers (0..9) into `row`.
// Returns false on a malformed line; `row` may then be partially written.
static bool parse_csv_row(const char *line, bitmap_t row[MATRIX_SIZE]) {
    const char *position = line;

    for (int col = 0; col < MATRIX_SIZE; col++) {
        position = skip_space(position);

        errno = 0;
        char *end;
        long value = strtol(position, &end, 10);
        // Reject a missing number, overflow and anything but 0..9.
        if (position == end || errno == ERANGE || value < 0 || value > 9) {
            return false;
        }
        row[col] = (bitmap_t)value;
        position = skip_space(end);
        // Values are separated by commas; none is expected after the last.
        if (col < MATRIX_SIZE - 1) {
            if (*position != ',') {
                return false;
            }
            position++;
        }
    }

    // Only whitespace, including the newline, may follow the last value.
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

    // Parse into a local matrix so that the output is untouched on failure.
    matrix_t parsed;
    char line[256];
    bool valid = true;
    for (int row = 0; row < MATRIX_SIZE; row++) {
        // Fail on a missing row, a line too long for the buffer (no newline
        // although the file has not ended) or a malformed row.
        if (fgets(line, sizeof(line), file) == NULL ||
            (strchr(line, '\n') == NULL && !feof(file)) ||
            !parse_csv_row(line, parsed[row])) {
            valid = false;
            break;
        }
    }

    // Nothing may follow the last row.
    if (valid && fgetc(file) != EOF) {
        valid = false;
    }
    // A read error can look like the end of the file, so check explicitly.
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
        // Horizontal rule above each band of squares.
        if (row % SQUARE_SIZE == 0) {
            fputs(HORIZONTAL_LINE, stdout);
        }
        for (int col = 0; col < MATRIX_SIZE; col++) {
            // Vertical rule to the left of each square, a space elsewhere.
            printf("%c%u", col % SQUARE_SIZE == 0 ? '|' : ' ',
                   (unsigned)(*matrix)[row][col]);
        }
        fputs("|\n", stdout);
    }
    fputs(HORIZONTAL_LINE, stdout);
}
