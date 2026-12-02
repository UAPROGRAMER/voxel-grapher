cmake_minimum_required(VERSION 4.0)
project(voxel-grapher-project LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_BUILD_TYPE Release)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
  "${CMAKE_CURRENT_SOURCE_DIR}/dest/Voxel Grapher"
)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libraries" FORCE)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# GLAD

file(GLOB glad CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}/extern/glad/src/glad.c
)

# GLFW

set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
set(USE_MSVC_RUNTIME_LIBRARY_DLL OFF CACHE BOOL "" FORCE)

add_subdirectory(extern/glfw)

# IMGUI

file(GLOB imgui CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}/extern/imgui/*.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/extern/imgui/*.c
  ${CMAKE_CURRENT_SOURCE_DIR}/extern/imgui/backends/imgui_impl_glfw.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/extern/imgui/backends/imgui_impl_opengl3.cpp
)

# GLM

add_subdirectory(extern/glm)

# tomlplusplus

add_subdirectory(extern/tomlplusplus)

# SOURCE

file(GLOB source CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/common/*.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/*.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/gui/*.cpp
)

# EXECUTABLE

find_package(OpenGL REQUIRED)

if(WIN32)
  add_executable(voxel-grapher WIN32 ${glad} ${source} ${imgui} voxel-grapher.rc)
  # This one is for MSVC so be carefull!
elseif(UNIX AND NOT APPLE)
  add_executable(voxel-grapher ${glad} ${source} ${imgui})
  target_link_libraries(voxel-grapher dl pthread)
  target_link_options(
    voxel-grapher PRIVATE "-static"
  )
endif()

target_link_libraries(voxel-grapher PRIVATE
  glfw OpenGL::GL glm tomlplusplus::tomlplusplus
)

target_include_directories(voxel-grapher PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/extern/glad/include
  ${CMAKE_CURRENT_SOURCE_DIR}/extern/imgui
  ${CMAKE_CURRENT_SOURCE_DIR}/extern/
)

set_target_properties(voxel-grapher PROPERTIES
  OUTPUT_NAME "Voxel Grapher"
)

# WARNINGS

add_compile_options(
  -Wall
  -Wextra
  -Wpedantic
  -Wconversion
  -Wsign-conversion
  -Wfloat-equal
  -Wformat=2
  -Wformat-security
  -Wnull-dereference
  -Wshadow
  -Wpointer-arith
  -Wcast-align
  -Wmissing-declarations
  -Woverloaded-virtual
  -Wnon-virtual-dtor
  -Wunused
  -Wuninitialized
)

# CUSTOM COMMANDS

add_custom_command(TARGET voxel-grapher POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/data
    $<TARGET_FILE_DIR:voxel-grapher>/data
)