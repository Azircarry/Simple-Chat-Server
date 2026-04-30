cmake_minimum_required(VERSION 3.0)
project(baseclient)

#配置编译选项
set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} -g)

#配置头文件搜多路径
#include_directories()
#配置库文件搜索路径
#link_directories()

#配置需要编译的源文件列表  
set(SRC_LIST ./client.cpp)    # ./表示 当前路径

#把 .当前路径下的所有源文件名字放入变量名SRC_LIST里面  
#aux_source_directory(. SRC_LIST)

#表示生成可执行文件client 由SRC_LIST变量所定义的原文件编译而来
add_executable(client ${SRC_LIST})
#表示client这个目标程序，需要连接muduo_net muduo_base pthread这三个库文件
target_link_libraries(client muduo_net muduo_base pthread)