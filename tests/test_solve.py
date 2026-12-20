"""Tests for the sudoku_c extension. Run from the repository root."""

import re
from importlib.metadata import version

import numpy as np
import pytest  # pyright: ignore[reportMissingImports]

from sudoku_c import __version__, check, solve

# Must match the message in src/bridge.cpp
INVALID_INPUT = "Input array must be of type uint16(9,9)"


def load(name: str, dtype: type = np.uint16) -> np.ndarray:
    """Load the puzzle data/<name>.csv as an array of the given dtype."""
    return np.loadtxt(f"data/{name}.csv", delimiter=",").astype(dtype)


def test_version():
    """The compiled-in version matches the package metadata."""
    assert __version__ == version("sudoku_c")


@pytest.mark.parametrize("name", ["easy", "hard", "evil_1", "evil_2"])
def test_solve(name):
    """Solvable puzzles yield a valid grid that keeps the givens."""
    x = load(name)

    y = solve(x)

    assert check(y)
    # givens are kept as they are
    assert np.all(y[x != 0] == x[x != 0])


def test_solve_no_solution():
    """A well-formed puzzle without a solution raises an error."""
    with pytest.raises(RuntimeError, match="No solution found"):
        solve(load("bad_1"))


def test_solve_invalid_input():
    """solve() rejects malformed input."""
    with pytest.raises(RuntimeError, match=re.escape(INVALID_INPUT)):
        solve(load("bad_2"))


@pytest.mark.parametrize("dtype", [np.uint16, np.uint32])
def test_check_invalid_input(dtype):
    """check() rejects malformed input, also after dtype conversion."""
    with pytest.raises(RuntimeError, match=re.escape(INVALID_INPUT)):
        check(load("bad_2", dtype))


def test_check_unsolved():
    """A grid that still has blanks is not a valid solution."""
    assert not check(load("easy"))
