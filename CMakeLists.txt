cmake_minimum_required(VERSION 3.11) # FetchContent is available in 3.11+
project(auntengine)

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Dependencies

# Raylib
set(RAYLIB_VERSION 6.0)
include(FetchContent)
FetchContent_Declare(
    raylib
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
)
FetchContent_GetProperties(raylib)
if (NOT raylib_POPULATED) # Have we downloaded raylib yet?
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(raylib)
endif()

# Box2D
set(BOX2D_VERSION 3.2.0)
FetchContent_Declare(
    box2d
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/erincatto/box2d/archive/refs/tags/v${BOX2D_VERSION}.tar.gz
)
FetchContent_GetProperties(box2d)
if (NOT box2d_POPULATED)
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(box2d)
endif()

if (NOT DEFINED PLATFORM)
    set(PLATFORM "DESKTOP")
endif()

if (NOT DEFINED WINDOWS)
    set(WINDOWS "FALSE")
endif()



# Our Project

set (CMAKE_RUNTIME_OUTPUT_DIRECTORY ..)
include_directories("include" "src")
file(GLOB SRCS "include/*.h" "src/*.cpp")
add_executable(${PROJECT_NAME} ${SRCS} main.cpp)
#set(raylib_VERBOSE 1)
target_link_libraries(${PROJECT_NAME} raylib box2d)

# Windows compilation
if (${WINDOWS} STREQUAL "TRUE")
    target_link_libraries(${PROJECT_NAME} opengl32 gdi32 winmm)
    target_link_libraries(${PROJECT_NAME} --static)
endif()

# Web Configurations
# TODO: Make this possible
if (${PLATFORM} STREQUAL "Web")
    set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".html") # Tell Emscripten to build an example.html file.
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -s USE_GLFW=3 -s ASSERTIONS=1 -s WASM=1 -s ASYNCIFY --preload-file ../res")
endif()

# Checks if OSX and links appropriate frameworks (Only required on MacOS)
if (APPLE)
    target_link_libraries(${PROJECT_NAME} "-framework IOKit")
    target_link_libraries(${PROJECT_NAME} "-framework Cocoa")
    target_link_libraries(${PROJECT_NAME} "-framework OpenGL")
    target_link_libraries(${PROJECT_NAME} "-framework QuartzCore")
endif()
