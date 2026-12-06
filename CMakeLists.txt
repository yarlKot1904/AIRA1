cmake_minimum_required(VERSION 3.20)

project(HammurabiLab LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(HammurabiLab
    src/main.cpp
    src/Game.cpp
    src/Save.cpp
)

target_include_directories(HammurabiLab PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(HammurabiLab PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(HammurabiLab PRIVATE
        /W4
        /permissive-
        /utf-8
    )
endif()