# Minimalna wymagana wersja CMake
cmake_minimum_required(VERSION 3.15)

# Nazwa głównego projektu
project(PacManGame)

# Ustawienie folderu dla wyników CMAKE
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Dodanie podkatalogu 'server'
# CMake automatycznie wyszuka plik CMakeLists.txt w tym katalogu
add_subdirectory(server)

# Dodanie podkatalogu 'client'
add_subdirectory(client)