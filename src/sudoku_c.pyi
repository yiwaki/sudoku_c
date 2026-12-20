"""Type stubs for the sudoku_c extension module (see bridge.cpp)."""

import numpy as np
import numpy.typing as npt

__version__ = "0.1.0"

def check(x: npt.NDArray[np.uint16]) -> bool:
    """Return True if ``x`` is a completely and correctly filled grid.

    ``x`` is a 9x9 array of digits, where 0 means blank.

    Raises:
        RuntimeError: If the shape is not (9, 9) or a value is above 9.
    """

def solve(x: npt.NDArray[np.uint16]) -> npt.NDArray[np.uint16]:
    """Solve the puzzle ``x`` and return the filled grid as a new array.

    ``x`` is a 9x9 array of digits, where 0 means blank. It is not modified.
    If the puzzle has several solutions, the first one found is returned.

    Raises:
        RuntimeError: If the shape is not (9, 9), a value is above 9, or the
            puzzle has no solution.
    """
