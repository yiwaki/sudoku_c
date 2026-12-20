"""Build script for the sudoku_c extension module."""

import platform

import pybind11  # pyright: ignore[reportMissingImports]
from setuptools import (  # pyright: ignore[reportMissingModuleSource]
    Extension,
    find_packages,
    setup,
)

extra_args = []
if platform.system() == "Windows":
    # MSVC: silence code page warning C4819, optimize, read sources as UTF-8
    extra_args += ["/wd4819", "/O2", "/utf-8"]
else:
    # macOS/Linux (GCC/Clang)
    extra_args += ["-O3"]

# Solver sources plus the Python binding. main.c and io.c belong only to the
# command-line program, which is built with CMake.
ext_modules = [
    Extension(
        "sudoku_c",
        sources=[
            "src/bridge.cpp",
            "src/sudoku.c",
            "src/matrix.c",
            "src/bitmap.c",
        ],
        include_dirs=[
            pybind11.get_include(),
            "src/include",
        ],
        language="c++",
        extra_compile_args=extra_args,
    ),
]

setup(
    name="sudoku_c",
    version="0.1.0",
    packages=find_packages(where="src"),
    package_dir={"": "src"},
    ext_modules=ext_modules,
    package_data={
        "sudoku_c": ["*.pyi", "py.typed"],
    },
    zip_safe=False,
)
