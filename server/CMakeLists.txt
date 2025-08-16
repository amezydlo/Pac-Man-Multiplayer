# Minimalna wymagana wersja CMake
cmake_minimum_required(VERSION 3.28)

# Nazwa projektu
project(PacManServer CXX)

# Ustawienie standardu C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# -------------------- ENet - Pobranie i konfiguracja --------------------

include(FetchContent)
FetchContent_Declare(
  enet
  GIT_REPOSITORY https://github.com/lsalzman/enet.git
  GIT_TAG        v1.3.18
)
FetchContent_MakeAvailable(enet)

# -------------------- Automatyczne dodawanie plików źródłowych --------------------

# Ustawienie katalogów
set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Dodanie katalogu nagłówkowego do ścieżek include
# To jest kluczowe, aby kompilator mógł znaleźć pliki .h z katalogu 'include'
include_directories(${INC_DIR})

# Wyszukiwanie wszystkich plików .cpp w katalogu 'src'
file(GLOB_RECURSE SOURCE_FILES "${SRC_DIR}/*.cpp")

# Stworzenie celu wykonywalnego
message("The value of CMAKE_SOURCE_DIR is: ${CMAKE_CURRENT_SOURCE_DIR}")
add_executable(PacManServer ${SOURCE_FILES})

# -------------------- Połączenie biblioteki ENet z serwerem --------------------

# target_link_libraries(PacManServer PRIVATE enet)

if(WIN32)
 target_link_libraries(PacManServer PRIVATE ws2_32)
endif()