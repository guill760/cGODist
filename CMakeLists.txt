cmake_minimum_required(VERSION 4.2)
project(cGODist)

set(CMAKE_CXX_STANDARD 23)
set(sources_prj main.cpp)
set(sources_library src/src/ConfigurationLoader.cpp src/src/Logger.cpp src/src/DbTxtFileStrategy.cpp src/src/Utils.cpp)

add_library(cGOLib SHARED ${sources_library})
include_directories(src/headers)
add_executable(cGODist ${sources_prj})
target_include_directories(cGODist PUBLIC src/headers)
target_link_libraries(cGODist cGOLib)
