cmake_minimum_required(VERSION 3.15)
project(cosmos VERSION 0.1 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -g -O0)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

add_compile_options(-Wall -Wextra -g)

file(GLOB PROJECT_SOURCES
  "${PROJECT_SOURCE_DIR}/src/main.cpp"
  "${PROJECT_SOURCE_DIR}/src/glad.c"
)

add_library(glad STATIC src/glad.c)
target_include_directories(glad PUBLIC ${CMAKE_SOURCE_DIR}/lib)

add_executable(cosmos ${PROJECT_SOURCES})
target_link_libraries(cosmos PRIVATE glad)

find_package(glfw3 3.4 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(Freetype REQUIRED)

include(FetchContent)

FetchContent_Declare(
  font_renderer
  GIT_REPOSITORY https://github.com/Aurelien-vr/font-renderer.git
  GIT_TAG 92a842076def485610bf2f9e67d704dc322f2c29
)

FetchContent_Declare(
  imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui
  GIT_TAG v1.93.0
)

set(ENABLE_ASAN OFF CACHE BOOL "Disable FontRenderer AddressSanitizer for Cosmos")
FetchContent_MakeAvailable(font_renderer)
FetchContent_MakeAvailable(imgui)

add_library(imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/imgui_demo.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui SYSTEM PUBLIC
  ${imgui_SOURCE_DIR}
  ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(imgui PUBLIC glfw OpenGL::GL)

add_custom_command(TARGET cosmos POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          "${font_renderer_SOURCE_DIR}/src/ressources"
          "$<TARGET_FILE_DIR:cosmos>/ressources"
)

# Link using the modern imported target for GLFW
target_link_libraries(cosmos PRIVATE
  glad
  font_renderer
  imgui
  glfw
  OpenGL::GL
  Freetype::Freetype
)
