cmake_minimum_required(VERSION 3.20)
project(CameraCapture)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

add_executable(CameraCapture main.cpp)

target_include_directories(CameraCapture PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(CameraCapture PRIVATE ${OpenCV_LIBS})
