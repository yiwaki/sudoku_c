set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
cmake_minimum_required(VERSION 3.28)

if(DEFINED CMAKE_C_COMPILER AND NOT EXISTS "${CMAKE_C_COMPILER}")
  unset(CMAKE_C_COMPILER CACHE)
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

project(sudoku VERSION 0.1.0 LANGUAGES C)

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

target_link_libraries(sudoku PRIVATE m)

add_test(NAME bf_test COMMAND sudoku ../data/easy.csv)

install(TARGETS sudoku
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)
