#关于项目的编译 使用编译命令的话 一般包含以下几个部分
#g++ src/server.cpp -o bin/server -std=c++17 -O2 -g -Wall -I./include -L./lib -lmuduo_net -lpthread 
# g++：C++ 编译器前端。
# -std=c++17：指定使用 C++17 标准编译（根据项目需要可选 C++11/14/20）。
# -O2：优化级别 2（常见优化，平衡编译速度和运行效率，发布时常用；调试时可用 -O0 或去掉）。
# -g：生成调试信息，便于 gdb 调试（发布版可去掉）。
# -Wall：开启大部分常见警告（建议始终开启）。
# -I./include：添加头文件搜索路径，-I 后跟目录，编译时会在该目录下查找 #include 的文件。
# -L./lib：添加库文件搜索路径，-L 后跟目录，链接时会在该目录下查找库文件。
# -lmuduo_net：链接 libmuduo_net.so（或 .a）库，-l 后跟库名（去掉 lib 前缀和 .so 后缀）。这里还链接了 -lpthread（pthread 库）。
# src/main.cpp src/server.cpp：要编译的源文件列表，多个文件用空格分隔。
# -o bin/server：指定输出的可执行文件名为 bin/server（会在 bin 目录下生成 server 文件）


#https://blog.csdn.net/qq_39271974/article/details/159463880


# cmake_minimum_required(VERSION 3.10)
# project(muduo_server)

# #配置编译选项
# set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} -g)


#添加头文件所在路径
#include_directories()
#添加库文件所在路径
#link_directories()

#配置最终的可执行文件输出的路径  
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)  #将可执行文件输出的路径设置为 该CMkaeLists.txt所在目录下的bin目录 如果没有bin目录 则会自动创建

#配置需要编译的源文件列表 
set(SRC_LIST muduo_server.cpp)

#表示生成可执行文件server 由SRC_LIST变量所定义的原文件编译而来
add_executable(server ${SRC_LIST})    # 直接写为 add_executable(server muduo_server.cpp) 是一样的

#如果源文件特别多  恰好又需要将所有的源文件进行编译
#定义了一个SRC_LIST变量 包含了该目录下所有的源文件
#aux_source_directory(. SRC_LIST)

#表示server这个目标程序，需要连接muduo_net muduo_base pthread这三个库文件
target_link_libraries(server muduo_net muduo_base pthread)