cmake_minimum_required(VERSION 3.16)

project(PROJECT_ROBO_1012 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(OpenCV_DIR "${CMAKE_CURRENT_LIST_DIR}/opencv/build/x64/vc15/lib")
find_package(OpenCV REQUIRED)

add_executable(PROJECT_ROBO_1012    main.cpp
                                    basic.cpp)
# add_executable(PROJECT_ROBO_1012    temp.cpp)

target_include_directories(PROJECT_ROBO_1012 PRIVATE ${OpenCV_INCLUDE_DIR})
target_link_libraries(PROJECT_ROBO_1012 PRIVATE ${OpenCV_LIBS})
target_compile_options(PROJECT_ROBO_1012 PRIVATE /utf-8)

foreach(_lib ${OpenCV_LIBS})
    if(TARGET ${_lib})
        add_custom_command(TARGET PROJECT_ROBO_1012 POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    $<TARGET_FILE:${_lib}>
                    $<TARGET_FILE_DIR:PROJECT_ROBO_1012>)
    endif()
endforeach()
