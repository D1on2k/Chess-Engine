cmake_minimum_required(VERSION 3.16)

project(Chess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Chess  #WIN32
    Source/PawnAttacks.cpp
)

target_include_directories(Chess PRIVATE
    Includes
    Source
)

target_compile_definitions(Chess PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

# Link the usual Win32 libraries (user32 + gdi32 cover the code you posted)
target_link_libraries(Chess PRIVATE
    user32
    gdi32
)

# Copy Assets next to the executable so the program can find the PNGs / font
add_custom_command(TARGET Chess POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Assets"
        "$<TARGET_FILE_DIR:Chess>/Assets"
)