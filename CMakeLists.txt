cmake_minimum_required(VERSION 3.10)
project(test-build)

# This line is the most important! 
# It says: "Make an executable named 'hello' from the file 'hello.cpp'"
add_executable(hello hello.cpp)
