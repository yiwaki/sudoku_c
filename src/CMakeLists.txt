set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
cmake_minimum_required(VERSION 3.28)

if(DEFINED CMAKE_C_COMPILER AND NOT EXISTS "${CMAKE_C_COMPILER}")
  unset(CMAKE_C_COMPILER CACHE)
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# The version is defined only in pyproject.toml.
set(PYPROJECT ${CMAKE_CURRENT_SOURCE_DIR}/../pyproject.toml)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${PYPROJECT})
file(STRINGS ${PYPROJECT} VERSION_LINE REGEX "^version = ")
if(NOT VERSION_LINE MATCHES "\"([0-9]+(\\.[0-9]+)*)")
  message(FATAL_ERROR "version not found in ${PYPROJECT}")
endif()

project(sudoku VERSION ${CMAKE_MATCH_1} LANGUAGES C)

include(CTest)
enable_testing()
include(GNUInstallDirs)

add_executable(sudoku
  main.c
  sudoku.c
  bitmap.c
  matrix.c
  io.c
)

target_include_directories(sudoku PUBLIC ${PROJECT_SOURCE_DIR}/include)

target_compile_features(sudoku PRIVATE c_std_11)

target_compile_options(sudoku PRIVATE
  $<$<C_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Wpedantic>
)

set(DATA_DIR ${PROJECT_SOURCE_DIR}/../data)
foreach(puzzle easy hard evil_1 evil_2)
  add_test(NAME solve_${puzzle} COMMAND sudoku ${DATA_DIR}/${puzzle}.csv)
endforeach()

add_test(NAME no_solution COMMAND sudoku ${DATA_DIR}/bad_1.csv)
add_test(NAME invalid_csv COMMAND sudoku ${DATA_DIR}/bad_2.csv)
set_tests_properties(no_solution invalid_csv PROPERTIES WILL_FAIL TRUE)

install(TARGETS sudoku
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)
