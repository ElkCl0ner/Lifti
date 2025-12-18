cmake_minimum_required(VERSION 4.0)
project(Lifti)


# ----------------------
# Set CXX Standard
# ----------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# ----------------------
# Packages
# ----------------------
find_package(OpenGL REQUIRED)
find_package(OpenCL REQUIRED)


# ----------------------
# CMake Extensions
# ----------------------
include(FetchContent)


# ----------------------
# Fetch OpenCL Headers
# ----------------------
FetchContent_Declare(
    opencl
    GIT_REPOSITORY https://github.com/KhronosGroup/OpenCL-Headers.git
    GIT_TAG v2025.07.22
)

FetchContent_MakeAvailable(opencl)

# ----------------------
# Fetch zlib
# ----------------------
FetchContent_Declare(
    zlib
    GIT_REPOSITORY https://github.com/madler/zlib.git
    GIT_TAG v1.3.1
)

FetchContent_MakeAvailable(zlib)


# ----------------------
# Fetch NFD-Extended
# ----------------------
FetchContent_Declare(
    nfd
    GIT_REPOSITORY https://github.com/btzy/nativefiledialog-extended.git
    GIT_TAG v1.2.1
)

FetchContent_MakeAvailable(nfd)

# TODO: Verify if I need to explicitely include (or check the existance of) the dependencies myself.


# ----------------------
# Fetch GLFW
# ----------------------
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)

FetchContent_MakeAvailable(glfw)


# ----------------------
# Fetch Dear ImGui
# ----------------------
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.83
)

FetchContent_MakeAvailable(imgui)

# Add ImGui library target manually
set(IMGUI_SOURCES
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

add_library(imgui STATIC ${IMGUI_SOURCES})
target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)
target_link_libraries(imgui PUBLIC glfw)


# ----------------------
# Fetch ImPlot
# ----------------------
FetchContent_Declare(
    implot
    GIT_REPOSITORY https://github.com/epezent/implot.git
    GIT_TAG v0.16
)

FetchContent_MakeAvailable(implot)

# Add ImGui library target manually
set(IMPLOT_SOURCES
    ${implot_SOURCE_DIR}/implot.cpp
    ${implot_SOURCE_DIR}/implot_items.cpp
    ${implot_SOURCE_DIR}/implot_demo.cpp
)

add_library(implot STATIC ${IMPLOT_SOURCES})
target_include_directories(implot PUBLIC
    ${implot_SOURCE_DIR}
)
target_link_libraries(implot PUBLIC imgui)


# ----------------------
# Include Header Files
# ----------------------
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third-party/glad/include
)


# ----------------------
# Gather Source Files
# ----------------------
file(GLOB_RECURSE LIFTI_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
)

set(GLAD_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/third-party/glad/src/glad.c
)

set(ALL_SOURCES
    ${LIFTI_SOURCES}
    ${GLAD_SOURCES}
)


# -------------------------
# Executable
# -------------------------
add_executable(Lifti ${ALL_SOURCES})


# -------------------------
# Link Dependencies
# -------------------------
target_include_directories(Lifti PRIVATE ${opencl_SOURCE_DIR})
if(APPLE)
    target_link_libraries(Lifti PRIVATE OpenGL::GL ${OpenCL_LIBRARIES} "-framework OpenCL" zlib nfd glfw imgui implot)
else()
    target_link_libraries(Lifti PRIVATE OpenGL::GL ${OpenCL_LIBRARIES} zlib nfd glfw imgui implot)
endif()

