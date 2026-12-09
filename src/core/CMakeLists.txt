# GLOB with CONFIGURE_DEPENDS: new .cpp files are picked up automatically, so
# adding a file never requires editing this list.
file(GLOB_RECURSE MINICAD_CORE_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

add_library(minicad_core STATIC ${MINICAD_CORE_SOURCES})
target_include_directories(minicad_core PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(minicad_core PUBLIC minicad_warnings)
# T05 adds nlohmann_json here (see docs/DECISIONS.md D1).
