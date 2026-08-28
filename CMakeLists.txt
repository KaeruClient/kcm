cmake_minimum_required(VERSION 4.1)
project(Sample)

set(CMAKE_CXX_STANDARD 20)

add_executable(Sample main.cpp
        Address.hpp
        utils/patch.hpp
        utils/protect.hpp)
