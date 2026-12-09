cmake_minimum_required(VERSION 3.16)
project(CG25-app3D LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(assimp REQUIRED)

file(GLOB_RECURSE SRC_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

file(GLOB IMGUI_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/ImGui/*.cpp"
)

add_executable(CG25-app3D
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
    ${SRC_FILES}
    ${IMGUI_FILES}
)

target_include_directories(CG25-app3D PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/dependencies"
    "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/ImGui"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(CG25-app3D PRIVATE
    OpenGL::GL
    glfw
    glm::glm
    assimp::assimp
)

if(NOT MSVC)
    target_compile_options(CG25-app3D PRIVATE -include "${CMAKE_CURRENT_SOURCE_DIR}/compat_macos.h")
endif()

if(APPLE)
    target_link_libraries(CG25-app3D PRIVATE
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
endif()
