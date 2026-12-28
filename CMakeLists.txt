cmake_minimum_required(VERSION 3.16)
project(pubsubLib  VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON )

add_library(pubSub SHARED 
    src/Publisher.cpp
    src/Subscriber.cpp
)

target_include_directories(pubSub PUBLIC 
${CMAKE_SOURCE_DIR}/include 
)
target_compile_options(pubSub PRIVATE -Wall -Wextra)