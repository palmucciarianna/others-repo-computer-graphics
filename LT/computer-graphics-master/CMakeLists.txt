cmake_minimum_required(VERSION 3.10)

project(Computer-Graphics LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
find_package(glm REQUIRED)

add_library(glew_static STATIC third_party/glew/src/glew.c)
target_compile_definitions(glew_static PUBLIC GLEW_STATIC)
target_include_directories(glew_static PUBLIC third_party/glew/include)
target_link_libraries(glew_static PUBLIC ${OPENGL_LIBRARIES})

include_directories(${OPENGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIRS})

add_executable(bezier 01_bezier_curves/bezier.cpp)
target_link_libraries(bezier glew_static ${OPENGL_LIBRARIES} ${GLUT_LIBRARIES} glm::glm)

add_executable(model_viewer 03_model_viewer/main_students.cpp)
target_link_libraries(model_viewer glew_static ${OPENGL_LIBRARIES} ${GLUT_LIBRARIES} glm::glm)

add_executable(shaders 06_shaders/main_students.cpp)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fpermissive")
target_link_libraries(shaders glew_static ${OPENGL_LIBRARIES} ${GLUT_LIBRARIES} glm::glm)
