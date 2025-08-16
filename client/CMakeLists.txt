# Minimalna wymagana wersja CMake
cmake_minimum_required(VERSION 3.28)

# Nazwa projektu
project(PacManClient CXX)

# Wymagania kompilatora C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# -------------------- Pobieranie ENet i SFML --------------------

include(FetchContent)

# Pobieranie ENet
FetchContent_Declare(
    enet
    GIT_REPOSITORY https://github.com/lsalzman/enet.git
    GIT_TAG        v1.3.18
)

# Pobieranie SFML
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.1
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(enet SFML)

# -------------------- Automatyczne dodawanie plików źródłowych i nagłówkowych --------------------

# Ustawienie katalogów
set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(ASSETS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/assets)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Dodanie katalogu nagłówkowego do ścieżek include
include_directories(${INC_DIR})

# Wyszukiwanie wszystkich plików .cpp w katalogu 'src'
file(GLOB_RECURSE SOURCE_FILES "${SRC_DIR}/*.cpp")

# Stworzenie celu wykonywalnego
add_executable(PacManClient ${SOURCE_FILES})

# -------------------- Połączenie bibliotek z klientem --------------------

# Połączenie klienta z bibliotekami ENet i SFML
# Cele SFML::graphics, SFML::window, SFML::system są dostępne dzięki FetchContent
target_link_libraries(PacManClient PRIVATE
   # enet
    SFML::Graphics
    SFML::Window
    SFML::System
)

# W przypadku Windows, biblioteki ENet i SFML wymagają dodatkowych bibliotek
if(WIN32)
  target_link_libraries(PacManClient PRIVATE ws2_32)
 endif()

# -------------------- Obsługa zasobów (assets) --------------------

# Skopiowanie katalogu 'assets' do katalogu kompilacji
add_custom_command(
    TARGET PacManClient
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${ASSETS_DIR} $<TARGET_FILE_DIR:PacManClient>/assets
)