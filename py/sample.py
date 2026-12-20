"""Solve the Sudoku puzzle in a CSV file and print the result.

Usage: python sample.py filename
"""

import sys
import time

import numpy as np
from numpy.typing import NDArray

from sudoku_c import __version__, check, solve

print(f"sudoku_c ver.{__version__}")


def print_sudoku(board: NDArray[np.uint16]) -> None:
    """Print a 9x9 board with rules between the 3x3 squares."""
    HORIZONTAL_LINE = "+-----+-----+-----+"

    for row in range(9):
        # Horizontal rule above every third row
        if row % 3 == 0:
            print(HORIZONTAL_LINE)

        row_str = ""
        for col in range(9):
            # Vertical rule to the left of every third column
            row_str += f"|{board[row, col]}" if col % 3 == 0 else f" {board[row, col]}"

        row_str += "|"
        print(row_str)

    # Closing horizontal rule
    print(HORIZONTAL_LINE)


if len(sys.argv) == 1:
    print(f"usage: {sys.argv[0]} filename")
    exit(1)

try:
    filepath = sys.argv[1]
    x = np.loadtxt(filepath, delimiter=",").astype(np.uint16)
    print("Problem:")
    print_sudoku(x)

    # Time the solver only, excluding file input and printing
    start = time.perf_counter()

    y = solve(x)

    end = time.perf_counter()
    elapsed = end - start

    print("Solution:")
    print_sudoku(y)

    print(f"elapsed time: {elapsed:.6f}")

except Exception as e:
    print(f"Error: {e}", file=sys.stderr)
    exit(1)

# The solution must agree with the problem exactly at the given (non-zero) cells
# and must be a valid grid
assert np.all((x == y) == (x != 0)), (
    "The solution is not consistent with the input problem."
)
assert check(y), "The solution is invalid."
