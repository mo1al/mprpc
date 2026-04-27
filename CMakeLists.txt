cmake_minimum_required(VERSION 3.0)
project(mprpc)
set(CMAKE_BUILD_TYPE "Debug")
#输出目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)
#头文件
include_directories(${PROJECT_SOURCE_DIR}/src/include)
include_directories(${PROJECT_SOURCE_DIR}/example)
#链接库
link_directories(${PROJECT_BINARY_DIR}/lib)
#src下找cmake继续编译
add_subdirectory(src)
add_subdirectory(example)

