cmake_minimum_required(VERSION 3.16)

project(cluster_development)
set(CMAKE_CXX_FLAGS "-fPIC")

add_executable(digital_cluster
    src/digital_cluster.cpp
    src/application.cpp
    src/glfw_window_utils.cpp
    src/cluster_GL_caller.cpp
    src/cluster_bar_utils.cpp
    src/shader_program.cpp
    src/buffer_manager.cpp
    src/debug_drawer.cpp
    src/text_renderer.cpp
    src/component.cpp
    src/circle.cpp
    src/utils.cpp
    src/glad.c
)

target_include_directories(digital_cluster PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(LIBS glfw GL EGL freetype pthread dl)
target_link_directories(digital_cluster PUBLIC libs)

target_link_libraries(digital_cluster PUBLIC ${LIBS})
set_target_properties(digital_cluster
	PROPERTIES
	RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin"
)