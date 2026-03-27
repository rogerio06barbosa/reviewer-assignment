cmake_minimum_required(VERSION 3.10)
project(DA2026_PRJ1_T07_G01)

set(CMAKE_CXX_STANDARD 17)

add_executable(Program
        src/Menu.cpp
        src/Parser.cpp
        src/EdmondsKarp.cpp
        src/AssignmentNetwork.cpp
        include/AssignmentNetwork.h
        include/DataTypes.h
        include/EdmondsKarp.h
)