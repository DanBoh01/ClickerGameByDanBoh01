cmake_minimum_required(VERSION 3.15)

project(ClickerGameByDanBoh01 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(RAYLIB_DIR "C:/Libraries/raylib")

add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${RAYLIB_DIR}/src"
)

target_link_directories(${PROJECT_NAME} PRIVATE
    "${RAYLIB_DIR}/build/raylib/Release"
    "${RAYLIB_DIR}/build/raylib/external/glfw/src/glfw.dir/Release"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    raylib glfw opengl32 winmm gdi32 user32 shell32
)