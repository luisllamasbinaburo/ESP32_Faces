cmake_minimum_required(VERSION 3.14)
project(face_sim CXX)

# Designated initializers in the examples need C++20 on MSVC (GCC/Clang accept them earlier)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../src)
file(GLOB LIB_SOURCES ${LIB_DIR}/*.cpp)

# SplineLib (https://github.com/luisllamasbinaburo/Arduino-Spline): use a local
# copy if SPLINELIB_DIR points to its "src" folder, otherwise download it
set(SPLINELIB_DIR "" CACHE PATH "Path to the src folder of SplineLib")
if(NOT SPLINELIB_DIR)
  include(FetchContent)
  FetchContent_Declare(splinelib
    GIT_REPOSITORY https://github.com/luisllamasbinaburo/Arduino-Spline.git
    GIT_TAG main)
  FetchContent_MakeAvailable(splinelib)
  set(SPLINELIB_DIR ${splinelib_SOURCE_DIR}/src)
endif()

add_executable(face_sim main.cpp ${LIB_SOURCES})
target_include_directories(face_sim PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/arduino ${LIB_DIR} ${SPLINELIB_DIR})

if(MSVC)
  target_compile_options(face_sim PRIVATE /W3 /wd4244 /wd4305 /D_CRT_SECURE_NO_WARNINGS)
else()
  target_compile_options(face_sim PRIVATE -Wall -Wextra -Wno-missing-field-initializers)
endif()
