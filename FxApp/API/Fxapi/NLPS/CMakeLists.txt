cmake_minimum_required(VERSION 3.9)
project(NLPSManager)

set(CMAKE_CXX_STANDARD 11)

add_subdirectory(addlib)

add_executable(NLPSManager main.cpp)

target_link_libraries(NLPSManager accliblibrary pthread)
