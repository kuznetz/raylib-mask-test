cmake_minimum_required(VERSION 3.5)
project(raylib-mask CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#ZLib-NG
find_package(ZLIB REQUIRED PATHS libs/zlib-ng-2.2.4)
set( ZLIB_LIBRARY ZLIB::ZLIB )
#message ( STATUS "DIR ${ZLIB_INCLUDE_DIRS}" )

# Adding libpng
#set(PNG_SHARED OFF)
#set(PNG_TESTS OFF)
#set(PNG_TOOLS OFF)
#set(PNG_BUILD_ZLIB OFF)
#add_subdirectory( ${CMAKE_SOURCE_DIR}/libs/libpng ${CMAKE_CURRENT_BINARY_DIR}/libs/libpng )

# Adding Raylib
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # don't build the supplied examples
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE) # don't build the supplied example games
add_subdirectory( ${CMAKE_SOURCE_DIR}/libs/raylib ${CMAKE_CURRENT_BINARY_DIR}/libs/raylib )
set(GLFW_INCLUDE "${CMAKE_SOURCE_DIR}/libs/raylib/external/glfw/include/GLFW")

add_executable(raylib-mask)
file(GLOB_RECURSE PRJ_SOURCES CONFIGURE_DEPENDS "src/*.cpp" "src/*.h" "src/*.hpp")
target_sources(raylib-mask PRIVATE ${PRJ_SOURCES} )
target_include_directories(raylib-mask PRIVATE ${GLFW_INCLUDE})
target_include_directories(raylib-mask PRIVATE ${CMAKE_SOURCE_DIR}/libs/includes)
target_link_libraries(raylib-mask PRIVATE raylib ZLIB::ZLIB)
set_property(TARGET raylib-mask PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/data")
