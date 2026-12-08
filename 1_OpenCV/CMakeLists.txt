project(test)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV REQUIRED)

add_executable(test Homework/1_OpenCV/Task_2/part1_sign_detection.cpp)

target_include_directories(test PRIVATE ${OpenCV_INCLUDE_DIRS})

target_link_libraries(test PRIVATE ${OpenCV_LIBS})