"""Build script for the sudoku_c extension module."""

import platform
import re
from pathlib import Path

import pybind11  # pyright: ignore[reportMissingImports]
from setuptools import (  # pyright: ignore[reportMissingModuleSource]
    Extension,
    setup,
)

# The version is defined only in pyproject.toml. A regular expression is used
# because tomllib is not available in Python 3.10.
pyproject = Path(__file__).with_name("pyproject.toml").read_text(encoding="utf-8")
match = re.search(r'^version = "([^"]+)"', pyproject, re.MULTILINE)
if match is None:
    raise RuntimeError("version not found in pyproject.toml")
version = match.group(1)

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
        define_macros=[("SUDOKU_C_VERSION", version)],
        language="c++",
        extra_compile_args=extra_args,
    ),
]

setup(
    # The extension is a top-level module, so its type stubs are shipped as a
    # separate stub-only package (PEP 561). Other metadata is in pyproject.toml.
    packages=["sudoku_c-stubs"],
    package_dir={"": "src"},
    ext_modules=ext_modules,
    package_data={
        "sudoku_c-stubs": ["*.pyi"],
    },
    zip_safe=False,
)
