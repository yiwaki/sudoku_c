.PHONY: all
all: cmake develop ctest test

cmake:
ifeq ($(OS),Windows_NT)
	cmake -S src -B build -G "MinGW Makefiles"
else
	cmake -S src -B build
endif
	cmake --build build --config Release --target sudoku -j 12

develop:
	uv run python setup.py build_ext --inplace

ctest:
	ctest --test-dir build --output-on-failure

test:
	uv run pytest -v

run:
	./build/sudoku data/evil_2.csv

sample:
	uv run python py/sample.py data/evil_2.csv

clean:
ifeq ($(OS),Windows_NT)
	if exist build rmdir /s /q build
	if exist src\sudoku_c.cp*-win_amd64.pyd del /q src\sudoku_c.cp*-win_amd64.pyd
else
	rm -Rf build
	rm -Rf dist
	rm -Rf src/sudoku_c.egg-info/
	rm src/sudoku_c.cpython-*.so
endif
