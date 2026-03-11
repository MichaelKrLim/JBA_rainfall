cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(create_rainfall_table)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)

add_compile_options(-Wall -Wextra -pedantic -O3 -Werror)

add_executable(create_rainfall_table src/main.cpp src/parser.h src/types.h)

include(cmake/CPM.cmake)

CPMAddPackage(
	URI "gh:fnc12/sqlite_orm@1.9.1"
	OPTIONS "SQLITE_ORM_ENABLE_CXX_20"
)

target_link_libraries(create_rainfall_table PRIVATE sqlite_orm::sqlite_orm)
