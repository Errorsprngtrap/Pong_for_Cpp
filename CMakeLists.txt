cmake_minimum_required(VERSION 4.2)
project(Pong_for_C__)

set(CMAKE_CXX_STANDARD 23)

set(RAYLIB_DIR "J:/C++Game/raylib-5.5_win64_mingw-w64/raylib-5.5_win64_mingw-w64")

add_executable(Pong_for_C__ main.cpp
        Ball.cpp
        Ball.h
        Paddle.cpp
        Paddle.h
)

target_include_directories(Pong_for_C__ PRIVATE ${RAYLIB_DIR}/include)
target_link_directories(Pong_for_C__ PRIVATE ${RAYLIB_DIR}/lib)
target_link_libraries(Pong_for_C__ raylib winmm gdi32 opengl32)
set_target_properties(Pong_for_C__ PROPERTIES WIN32_EXECUTABLE TRUE)

file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})