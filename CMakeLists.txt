cmake_minimum_required(VERSION 4.2)
project(cGODist)

set(CMAKE_CXX_STANDARD 23)
include_directories(src/headers)
add_executable(cGODist main.cpp src/src/ConfigurationLoader.cpp src/src/Logger.cpp src/src/DbTxtFileStrategy.cpp src/src/Utils.cpp)
