cmake_minimum_required(VERSION 3.15)

project(MyProject LANGUAGES CXX)

add_executable(game main.cpp map.cpp commands.cpp quest.cpp inventory.cpp)