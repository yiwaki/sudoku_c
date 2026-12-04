#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>

#include <cstdint>
#include <cstring>
#include <stdexcept>

extern "C" {
#include "sudoku.h"
}

namespace py = pybind11;

static void _copy_to_matrix(const py::array_t<uint16_t> &input_matrix,
                            matrix_t *const matrix) {
    py::buffer_info info = input_matrix.request();
    if (info.ndim != 2 || info.shape[0] != MATRIX_SIZE ||
        info.shape[1] != MATRIX_SIZE) {
        throw std::runtime_error("Input array must be of type uint16(9,9)");
    }

    for (int row = 0; row < MATRIX_SIZE; row++) {
        for (int col = 0; col < MATRIX_SIZE; col++) {
            const char *address = static_cast<const char *>(info.ptr) +
                                  row * info.strides[0] + col * info.strides[1];
            uint16_t value;
            std::memcpy(&value, address, sizeof(value));
            if (value > 9) {
                throw std::runtime_error(
                    "Input array must be of type uint16(9,9)");
            }
            (*matrix)[row][col] = static_cast<bitmap_t>(value);
        }
    }
}

bool py_check(py::array_t<uint16_t> input_matrix) {
    matrix_t matrix;
    _copy_to_matrix(input_matrix, &matrix);
    return check(&matrix);
}

py::array_t<uint16_t> py_solve(py::array_t<uint16_t> input_matrix) {
    matrix_t start_state;
    _copy_to_matrix(input_matrix, &start_state);
    matrix_t result_state;

    if (!(solve(&start_state, &result_state))) {
        throw std::runtime_error("No solution found");
    }

    auto result = py::array_t<uint16_t>({MATRIX_SIZE, MATRIX_SIZE});
    py::buffer_info output_info = result.request();
    auto *output = static_cast<uint16_t *>(output_info.ptr);
    for (int row = 0; row < MATRIX_SIZE; row++) {
        for (int col = 0; col < MATRIX_SIZE; col++) {
            output[row * MATRIX_SIZE + col] = result_state[row][col];
        }
    }

    return result;
}

PYBIND11_MODULE(sudoku_c, m) {
    m.doc() = "Sudoku solver C extension";
    m.attr("__version__") = "0.1.0";
    m.def("check", &py_check, "Check if the result is valid");
    m.def("solve", &py_solve, "Solve the sudoku puzzle");
}
