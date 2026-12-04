.PHONY: all
all: clean cmake develop test ctest sample run

clean:
ifeq ($(OS),Windows_NT)
	rmdir /s /q build
	del /q src\sudoku_c\sudoku_c.cp*-win_amd64.pyd
else ifeq ($(shell uname),Darwin)
	rm -Rf build
	rm -Rf dist
	rm -Rf src/sudoku_c.egg-info/
	rm src/sudoku_c/sudoku_c.cpython-*-darwin.so
else
	rm -Rf build
	rm -Rf dist
	rm -Rf src/sudoku_c.egg-info/
	rm src/sudoku_c/sudoku_c.cpython-*-x86_64-linux-gnu.so
endif

cmake:
ifeq ($(OS),Windows_NT)
	cmake -S src/sudoku_c -B build -G "MinGW Makefiles"
else
	cmake -S src/sudoku_c -B build
endif
	cmake --build build --config Release --target sudoku -j 12

develop:
	uv run python setup.py build_ext --inplace

test:
	uv run pytest -v

ctest:
	ctest --test-dir build --output-on-failure

sample:
	uv run python py/sample.py data/evil_2.csv

run:
	./build/sudoku
