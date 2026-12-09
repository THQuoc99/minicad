include(FetchContent)
find_package(Catch2 3 QUIET)
if(NOT Catch2_FOUND)
    FetchContent_Declare(Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.2)
    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
endif()

# New test_*.cpp files are picked up automatically.
file(GLOB MINICAD_TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/test_*.cpp)
add_executable(minicad_tests ${MINICAD_TEST_SOURCES})
target_link_libraries(minicad_tests PRIVATE minicad_core Catch2::Catch2WithMain)

include(Catch)
catch_discover_tests(minicad_tests)
