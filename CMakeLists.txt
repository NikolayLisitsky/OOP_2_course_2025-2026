cmake_minimum_required(VERSION 3.10)

# Project name
project(oop_labs)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Установка Google Test
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.17.0
  TLS_VERIFY false
)
FetchContent_MakeAvailable(googletest)

if(TARGET_HOMEWORK)
message(STATUS "Target homework: ${TARGET_HOMEWORK}")
add_subdirectory(Labs_OOP/${TARGET_HOMEWORK})
else()
# Building all OOP_LABS
add_subdirectory(Labs_OOP/lab1)
# add_subdirectory(Labs_OOP/lab2)
# add_subdirectory(Labs_OOP/lab3)
# add_subdirectory(Labs_OOP/lab4)
# add_subdirectory(Labs_OOP/lab5)
# add_subdirectory(Labs_OOP/lab6)
# add_subdirectory(Labs_OOP/lab7)
endif()