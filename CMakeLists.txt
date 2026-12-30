cmake_minimum_required(VERSION 3.30)
project(learnSDL LANGUAGES CXX)

# set this for clangd language server
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")

# my rendering library, this also brings in SDL, SDL_image and SDL_ttf
add_subdirectory(vendored/nab2Dlib)
add_subdirectory(src)

# add warnings for my binaries
function(enable_warnings target)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
        target_compile_options(${target} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wshadow
            -Wconversion
            -Wsign-conversion
        )
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_compile_options(${target} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wshadow
            -Wconversion
            -Wsign-conversion
            -Wmisleading-indentation
        )
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_compile_options(${target} PRIVATE
            /W4 # Severe, specific, and informational warnings
            /permissive- # Enforces standards conformance
        )
    endif()
endfunction()

enable_warnings(nab2D)
enable_warnings(main)

# Link to nab2D, which also links the actual SDL3 libraries.
target_link_libraries(main PRIVATE nab2D)

# Automatically copy compile_commands.json to the central build/ folder on every configure
if(CMAKE_EXPORT_COMPILE_COMMANDS)
    add_custom_target(copy_compile_commands ALL
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_BINARY_DIR}/compile_commands.json"
                "${CMAKE_SOURCE_DIR}/build/compile_commands.json"
        COMMENT "Syncing compile_commands.json to central build directory for clangd..."
    )
endif()