cmake_minimum_required(VERSION 3.9)
project(accliblibrary)

set(CMAKE_CXX_STANDARD 11)

add_library(accliblibrary SHARED TextCompare.cpp TextCompare.h)
