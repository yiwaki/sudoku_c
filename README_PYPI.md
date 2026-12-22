# sudoku_c

[![PyPI](https://img.shields.io/pypi/v/sudoku_c)](https://pypi.org/project/sudoku_c/)
[![Python](https://img.shields.io/pypi/pyversions/sudoku_c)](https://pypi.org/project/sudoku_c/)
[![License](https://img.shields.io/pypi/l/sudoku_c)](https://github.com/yiwaki/sudoku_c/blob/master/LICENSE)

A lightning-fast Sudoku solver written in C, with a simple NumPy interface.

- **Fast**: the solver is written in plain C and compiled into a Python
  extension.
- **Simple**: two functions, `solve()` and `check()`, that take and return
  NumPy arrays.
- **Typed**: type stubs are included, so editors and type checkers know the API.
- **Prebuilt wheels** for Windows (x64), macOS (Intel and Apple silicon) and
  Linux (x86_64 and aarch64).

## Installation

```
pip install sudoku_c
```

Python 3.10 or later is required. NumPy is installed as a dependency.

## Quick start

```python
import numpy as np

from sudoku_c import check, solve

# 9x9 grid of digits, 0 = blank
puzzle = np.array(
    [
        [1, 3, 0, 7, 9, 0, 0, 4, 5],
        [0, 0, 5, 0, 0, 0, 0, 0, 6],
        [2, 0, 0, 0, 8, 0, 9, 0, 0],
        [3, 1, 0, 4, 6, 5, 8, 0, 0],
        [4, 0, 0, 0, 0, 0, 0, 0, 2],
        [0, 0, 7, 9, 3, 2, 0, 1, 4],
        [0, 0, 3, 0, 7, 0, 0, 0, 8],
        [7, 0, 0, 0, 0, 0, 3, 0, 0],
        [8, 9, 0, 0, 5, 4, 0, 2, 1],
    ],
    dtype=np.uint16,
)

solution = solve(puzzle)
print(solution)
print(check(solution))  # True
```

Output:

```
[[1 3 8 7 9 6 2 4 5]
 [9 7 5 2 4 3 1 8 6]
 [2 6 4 5 8 1 9 7 3]
 [3 1 2 4 6 5 8 9 7]
 [4 5 9 8 1 7 6 3 2]
 [6 8 7 9 3 2 5 1 4]
 [5 2 3 1 7 9 4 6 8]
 [7 4 1 6 2 8 3 5 9]
 [8 9 6 3 5 4 7 2 1]]
True
```

A puzzle can also be loaded from a CSV file of 9 rows of 9 comma-separated
digits:

```python
puzzle = np.loadtxt("puzzle.csv", delimiter=",").astype(np.uint16)
```

## API

### `solve(x) -> numpy.ndarray`

Solves the puzzle `x` and returns the filled grid as a new `uint16` array of
shape (9, 9).

- `x` is a 9x9 array of digits 0-9, where 0 means a blank cell. Other integer
  dtypes are converted to `uint16`.
- `x` itself is not modified.
- If the puzzle has more than one solution, the first one found is returned.
- Raises `RuntimeError` if the shape is not (9, 9), a value is above 9, or the
  puzzle has no solution.

### `check(x) -> bool`

Returns `True` if `x` is a completely and correctly filled grid: every row,
column and 3x3 box contains the digits 1-9 exactly once. A grid that still has
blanks returns `False`.

- Raises `RuntimeError` if the shape is not (9, 9) or a value is above 9.

### `__version__`

The version of the package, as a string.

## Links

- Source code: <https://github.com/yiwaki/sudoku_c>
- Issue tracker: <https://github.com/yiwaki/sudoku_c/issues>
- Sample puzzles: <https://github.com/yiwaki/sudoku_c/tree/master/data>
- About Sudoku: <https://en.wikipedia.org/wiki/Sudoku>

## License

MIT License. See [LICENSE](https://github.com/yiwaki/sudoku_c/blob/master/LICENSE).
