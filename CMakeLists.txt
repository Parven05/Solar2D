cmake_minimum_required(VERSION 3.16)
project(MySDL3Game LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Copy compile_commands.json for clangd etc.
add_custom_target(copy_compile_commands ALL
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${CMAKE_BINARY_DIR}/compile_commands.json
    ${CMAKE_SOURCE_DIR}/compile_commands.json
)

set(LIBRARIES_DIR ${CMAKE_SOURCE_DIR}/libraries)

include(FetchContent)

# --- GLM ---
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
    SOURCE_DIR ${LIBRARIES_DIR}/GLM
)
FetchContent_MakeAvailable(glm)

# --- SDL3 ---
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.20
    SOURCE_DIR ${LIBRARIES_DIR}/SDL3
)
FetchContent_MakeAvailable(SDL3)

# --- SDL3_Image ---
FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image
    GIT_TAG release-3.2.4
    SOURCE_DIR ${LIBRARIES_DIR}/SDL3_image
)
FetchContent_MakeAvailable(SDL3_image)

# --- SDL3_TTF ---
FetchContent_Declare(
    SDL3_ttf
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf
    GIT_TAG release-3.2.2
    SOURCE_DIR ${LIBRARIES_DIR}/SDL3_ttf
)
FetchContent_MakeAvailable(SDL3_ttf)

# --- SDL3_gfx (manual integration, skip its CMakeLists) ---
# FetchContent_Declare(
#     SDL3_gfx
#     GIT_REPOSITORY https://github.com/sabdul-khabir/SDL3_gfx.git
#     GIT_TAG v1.0.1
#     SOURCE_DIR ${LIBRARIES_DIR}/SDL3_gfx
# )

# # This actually downloads and sets SDL3_gfx_SOURCE_DIR
# FetchContent_MakeAvailable(SDL3_gfx)

# set(SDL3_GFX_SOURCES
#     ${SDL3_gfx_SOURCE_DIR}/SDL3_gfxPrimitives.c
#     ${SDL3_gfx_SOURCE_DIR}/SDL3_rotozoom.c
#     ${SDL3_gfx_SOURCE_DIR}/SDL3_framerate.c
#     ${SDL3_gfx_SOURCE_DIR}/SDL3_imageFilter.c
# )

# add_library(SDL3_gfx STATIC ${SDL3_GFX_SOURCES})
# target_include_directories(SDL3_gfx PUBLIC ${SDL3_gfx_SOURCE_DIR})
# target_link_libraries(SDL3_gfx PUBLIC SDL3::SDL3)

# --- Your project sources ---
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/include/*.h")

add_executable(main ${SOURCES} ${HEADERS})
set_target_properties(main PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
)

target_include_directories(main PRIVATE ${CMAKE_SOURCE_DIR}/include)

# --- Link libraries ---
if (UNIX AND NOT APPLE)
    target_link_libraries(main
        PRIVATE
            SDL3::SDL3
            SDL3_image::SDL3_image
            SDL3_ttf::SDL3_ttf
            #SDL3_gfx
            glm::glm
            pthread
            dl
    )
else()
    target_link_libraries(main
        PRIVATE
            SDL3::SDL3
            SDL3_image::SDL3_image
            SDL3_ttf::SDL3_ttf
           #SDL3_gfx
            glm::glm
    )
endif()
