cmake_minimum_required(VERSION 3.20)
project(blocks C)

set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
find_package(SDL3 REQUIRED CONFIG)

add_executable(blocks
    fps.c
    log.c
    posix_stubs.c
    ${ROOT}/lib/sqlite3/sqlite3.c
    ${ROOT}/lib/stb/stb.c
    ${ROOT}/src/block.c
    ${ROOT}/src/buffer.c
    ${ROOT}/src/camera.c
    ${ROOT}/src/input.c
    ${ROOT}/src/main.c
    ${ROOT}/src/map.c
    ${ROOT}/src/player.c
    ${ROOT}/src/rand.c
    ${ROOT}/src/save.c
    ${ROOT}/src/shader.c
    ${ROOT}/src/sky.c
    ${ROOT}/src/sound.c
    ${ROOT}/src/voxel.c
    ${ROOT}/src/worker.c
    ${ROOT}/src/world.c
)
set_target_properties(blocks PROPERTIES C_STANDARD 11)
target_compile_definitions(blocks PRIVATE SDL_ASSERT_LEVEL=0 SQLITE_OMIT_LOAD_EXTENSION SQLITE_OMIT_WAL SQLITE_DEFAULT_UNIX_VFS="unix-none")
target_include_directories(blocks PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${ROOT}/lib/jsmn ${ROOT}/lib/sqlite3 ${ROOT}/lib/stb)
target_compile_options(blocks PRIVATE -include ${CMAKE_CURRENT_SOURCE_DIR}/compat.h)
target_link_libraries(blocks PRIVATE SDL3::SDL3 m)

wut_create_rpx(blocks)
wut_create_wuhb(blocks CONTENT "${CMAKE_CURRENT_BINARY_DIR}/content" NAME "Blocks" SHORTNAME "Blocks")
