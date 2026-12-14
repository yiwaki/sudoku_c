import re

import numpy as np
import pytest  # pyright: ignore[reportMissingImports]

from sudoku_c import check, solve

INVALID_INPUT = "Input array must be of type uint16(9,9)"


def load(name: str, dtype: type = np.uint16) -> np.ndarray:
    return np.loadtxt(f"data/{name}.csv", delimiter=",").astype(dtype)


@pytest.mark.parametrize("name", ["easy", "hard", "evil_1", "evil_2"])
def test_solve(name):
    x = load(name)

    y = solve(x)

    assert check(y)
    # givens are kept as they are
    assert np.all(y[x != 0] == x[x != 0])


def test_solve_no_solution():
    with pytest.raises(RuntimeError, match="No solution found"):
        solve(load("bad_1"))


def test_solve_invalid_input():
    with pytest.raises(RuntimeError, match=re.escape(INVALID_INPUT)):
        solve(load("bad_2"))


@pytest.mark.parametrize("dtype", [np.uint16, np.uint32])
def test_check_invalid_input(dtype):
    with pytest.raises(RuntimeError, match=re.escape(INVALID_INPUT)):
        check(load("bad_2", dtype))


def test_check_unsolved():
    assert not check(load("easy"))
