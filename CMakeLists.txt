cmake_minimum_required(VERSION 3.20)
project(ak_image_detecter_test LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenCV REQUIRED)

set(SOURCES src/main.cpp)

add_executable(ak_image_detecter_test ${SOURCES})

target_link_libraries(ak_image_detecter_test PRIVATE ${OpenCV_LIBS})

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/test/"
     DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/test")