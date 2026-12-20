// Python bindings (pybind11) that expose the C solver to NumPy.

#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>

#include <cstdint>
#include <cstring>
#include <stdexcept>

// The solver is compiled as C, so its declarations need C linkage.
extern "C" {
#include "sudoku.h"
}

namespace py = pybind11;

// SUDOKU_C_VERSION is passed unquoted by setup.py (from pyproject.toml), which
// avoids compiler-specific quoting. Two steps are needed to expand the macro
// before it is turned into a string.
#define STRINGIFY(x) #x
#define TO_STRING(x) STRINGIFY(x)

// Error message for input of the wrong shape or with values above 9.
static const char *const INVALID_INPUT =
    "Input array must be of type uint16(9,9)";

// Copy a 9x9 NumPy array into a C matrix.
// Throws std::runtime_error (RuntimeError in Python) when the shape is not
// (9, 9) or a value is not in 0..9.
static void copy_to_matrix(const py::array_t<uint16_t> &input_matrix,
                           matrix_t *const matrix) {
    py::buffer_info info = input_matrix.request();
    if (info.ndim != 2 || info.shape[0] != MATRIX_SIZE ||
        info.shape[1] != MATRIX_SIZE) {
        throw std::runtime_error(INVALID_INPUT);
    }

    for (int row = 0; row < MATRIX_SIZE; row++) {
        for (int col = 0; col < MATRIX_SIZE; col++) {
            // Use the strides rather than assuming contiguous row-major data,
            // so that slices and transposed arrays work too.
            const char *address = static_cast<const char *>(info.ptr) +
                                  row * info.strides[0] + col * info.strides[1];
            // memcpy avoids unaligned access.
            uint16_t value;
            std::memcpy(&value, address, sizeof(value));
            if (value > 9) {
                throw std::runtime_error(INVALID_INPUT);
            }
            (*matrix)[row][col] = static_cast<bitmap_t>(value);
        }
    }
}

// Python: check(x) -> bool
// pybind11 converts arrays of other dtypes to uint16 before the call.
bool py_check(py::array_t<uint16_t> input_matrix) {
    matrix_t matrix;
    copy_to_matrix(input_matrix, &matrix);
    return check(&matrix);
}

// Python: solve(x) -> new uint16 array of shape (9, 9)
// Throws std::runtime_error (RuntimeError in Python) if there is no solution.
py::array_t<uint16_t> py_solve(py::array_t<uint16_t> input_matrix) {
    matrix_t start_state;
    copy_to_matrix(input_matrix, &start_state);

    matrix_t result_state;
    if (!solve(&start_state, &result_state)) {
        throw std::runtime_error("No solution found");
    }

    // The new array is contiguous and row-major like matrix_t, so it can be
    // filled with a single copy.
    auto result = py::array_t<uint16_t>({MATRIX_SIZE, MATRIX_SIZE});
    py::buffer_info output_info = result.request();
    static_assert(sizeof(bitmap_t) == sizeof(uint16_t),
                  "bitmap_t must be 16-bit");
    std::memcpy(output_info.ptr, result_state, sizeof(matrix_t));

    return result;
}

// Module definition; the name must match the extension name in setup.py.
PYBIND11_MODULE(sudoku_c, m) {
    m.doc() = "Sudoku solver C extension";
    m.attr("__version__") = TO_STRING(SUDOKU_C_VERSION);
    m.def("check", &py_check, "Check if the result is valid");
    m.def("solve", &py_solve, "Solve the sudoku puzzle");
}
