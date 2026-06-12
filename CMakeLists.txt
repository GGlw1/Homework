cmake_minimum_required(VERSION 3.10)

project(DINO_GAME)

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

aux_source_directory(src SRC_LIST)

set(SDL2_ROOT ${PROJECT_SOURCE_DIR}/lib/x86_64-w64-mingw32)

include_directories(
    ${SDL2_ROOT}/include
    ${PROJECT_SOURCE_DIR}/include
)

link_directories(${SDL2_ROOT}/lib)

add_executable(DINO_GAME ${SRC_LIST})

target_link_libraries(DINO_GAME PRIVATE
    mingw32
    SDL2main
    SDL2
    SDL2_image
    SDL2_ttf
    SDL2_mixer
)

if(WIN32)
    target_link_options(DINO_GAME PRIVATE -mwindows)
endif()