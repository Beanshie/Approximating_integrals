# minimalna wersja
cmake_minimum_required(VERSION 3.10)
# nazwa
project(ProjektCalki)
# standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# drzewko plików
add_executable(ProgramCalkujacy 
    main.cpp 
    analysis_csv.cpp 
    calculations.cpp
)

# Folder wyjściowy

# odczytanie ścieżki do projektu
get_filename_component(PROJECT_ROOT "${CMAKE_SOURCE_DIR}/.." ABSOLUTE)

# definicja folderu na dane wyj.
set(OUT_FOLDER "${PROJECT_ROOT}/dane_wyjsciowe")

# utworzenie folderu, jeśli go nie ma
file(MAKE_DIRECTORY "${OUT_FOLDER}")

# Utworzenie ścieżki do folderu danych wyj., dla kompilatora i kodu C++
target_compile_definitions(ProgramCalkujacy PRIVATE 
    FOLDER_DANYCH=\"${OUT_FOLDER}/\"
)