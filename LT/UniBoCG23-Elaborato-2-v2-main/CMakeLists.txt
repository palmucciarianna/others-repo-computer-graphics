cmake_minimum_required(VERSION 3.16)
project(UniboCG23-Elaborato-2-v2 VERSION 0.5.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
find_package(glm REQUIRED)
find_package(assimp REQUIRED)

set(FT_DISABLE_BROTLI ON)
set(FT_DISABLE_HARFBUZZ ON)
add_subdirectory("${PROJECT_SOURCE_DIR}/lib/freetype" EXCLUDE_FROM_ALL)

add_library(glew_static STATIC "${PROJECT_SOURCE_DIR}/lib/glew/src/glew.c")
target_compile_definitions(glew_static PUBLIC GLEW_STATIC)
target_include_directories(glew_static PUBLIC "${PROJECT_SOURCE_DIR}/lib/glew/include")
target_link_libraries(glew_static PUBLIC ${OPENGL_LIBRARIES})

file(GLOB SOURCES "${PROJECT_SOURCE_DIR}/src/*.cpp")

add_executable(UniboCG23-Elaborato-2-v2 ${SOURCES})
target_compile_definitions(UniboCG23-Elaborato-2-v2 PRIVATE GLM_ENABLE_EXPERIMENTAL)

target_include_directories(UniboCG23-Elaborato-2-v2 PRIVATE
    "${PROJECT_SOURCE_DIR}/third_party/shim"
    "${PROJECT_SOURCE_DIR}/lib/glew/include"
    "${PROJECT_SOURCE_DIR}/lib/freetype/include"
    ${OPENGL_INCLUDE_DIRS}
    ${GLUT_INCLUDE_DIRS}
)

target_link_libraries(UniboCG23-Elaborato-2-v2 PRIVATE
    glew_static
    ${OPENGL_LIBRARIES}
    ${GLUT_LIBRARIES}
    glm::glm
    freetype
    assimp::assimp
)
