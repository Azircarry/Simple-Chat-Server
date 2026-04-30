#定义了SRC_LIST变量，包含了当前目录下的所有源文件
aux_source_directory(. SRC_LIST)  #获取当前目录下所有源文件

#指定生成可执行文件
add_executable(chatserver ${SRC_LIST} db/db.cpp )

# add_executable(chatserver 
#     main.cpp 
#     chatserver.cpp 
#     chatservice.cpp
#     usermodel.cpp 
#     db/db.cpp   
# )

#链接库
target_link_libraries(chatserver muduo_net muduo_base pthread mysqlclient)