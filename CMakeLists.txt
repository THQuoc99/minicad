cmake_minimum_required(VERSION 3.16)
project(minicad VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(MINICAD_BUILD_UI "Build the Qt GUI (needs Qt6 Widgets)" ON)
option(MINICAD_BUILD_TESTS "Build unit tests" ON)
option(MINICAD_WERROR "Treat warnings as errors" OFF)

# One shared warning policy for every target.
add_library(minicad_warnings INTERFACE)
if(MSVC)
    target_compile_options(minicad_warnings INTERFACE /W4)
else()
    target_compile_options(minicad_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()
if(MINICAD_WERROR)
    target_compile_options(minicad_warnings INTERFACE $<IF:$<BOOL:${MSVC}>,/WX,-Werror>)
endif()

add_subdirectory(src/core)

# T07 creates src/platform/CMakeLists.txt; enabled automatically once it exists.
if(EXISTS ${CMAKE_SOURCE_DIR}/src/platform/CMakeLists.txt)
    add_subdirectory(src/platform)
endif()

# T09 creates src/ui/CMakeLists.txt; the GUI is skipped cleanly if Qt is missing.
if(MINICAD_BUILD_UI AND EXISTS ${CMAKE_SOURCE_DIR}/src/ui/CMakeLists.txt)
    find_package(Qt6 COMPONENTS Widgets QUIET)
    if(Qt6_FOUND)
        add_subdirectory(src/ui)
    else()
        message(WARNING "Qt6 not found: building core and tests only.")
    endif()
endif()

if(MINICAD_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
