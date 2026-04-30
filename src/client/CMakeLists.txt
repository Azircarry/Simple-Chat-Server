#定义了SRC_LIST变量，包含了当前目录下的所有源文件
aux_source_directory(. SRC_LIST)  #获取当前目录下所有源文件

#指定生成可执行文件
add_executable(client ${SRC_LIST})

#链接库
target_link_libraries(client muduo_net muduo_base pthread mysqlclient)