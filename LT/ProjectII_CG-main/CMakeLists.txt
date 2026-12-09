cmake_minimum_required(VERSION 3.16)
project(ProjectII_CG LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(assimp REQUIRED)

file(GLOB SRC_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/ProgettoII_CG/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/ProgettoII_CG/*.c"
)

add_executable(ProjectII_CG ${SRC_FILES})

target_include_directories(ProjectII_CG PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/ProgettoII_CG"
    "${CMAKE_CURRENT_SOURCE_DIR}/../CG25-app3D-master/dependencies"
    "${CMAKE_CURRENT_SOURCE_DIR}/../CG25-app3D-master/dependencies/include"
)

target_link_libraries(ProjectII_CG PRIVATE
    OpenGL::GL
    glfw
    glm::glm
    assimp::assimp
)

if(NOT MSVC)
    target_compile_options(ProjectII_CG PRIVATE -include "${CMAKE_CURRENT_SOURCE_DIR}/compat_macos.h")
endif()

if(APPLE)
    target_link_libraries(ProjectII_CG PRIVATE
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
endif()
