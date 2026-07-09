cmake_minimum_required(VERSION 3.10)
project(Rubrica CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED True)

# Directory per gli header
include_directories(include)

# Lista dei file sorgente (escludiamo shell.c perché contiene un main() usato per la CLI di SQLite)
file(GLOB SOURCES "src/*.cpp")
list(APPEND SOURCES "src/sqlite3.c")

# Creazione dell'eseguibile
add_executable(rubrica ${SOURCES})
