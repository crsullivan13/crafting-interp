cmake_minimum_required(VERSION 3.5.0)
project(lox-interp VERSION 0.1.0 LANGUAGES C CXX)

set(SOURCES src/main.c src/interp.c src/program.c src/tokens.c src/scanner.c src/token_type.c src/expr.c src/ast_printer.c src/parser.c)

add_compile_options(-Wall -Werror -g)
add_executable(lox-interp ${SOURCES})
target_include_directories(lox-interp PRIVATE "${PROJECT_SOURCE_DIR}/include")