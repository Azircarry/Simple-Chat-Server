#include <iostream>
#include <sys/socket.h>  
#include <arpa/inet.h>            // #include <netinet/in.h>
#include <unistd.h>
#include <cstring>

//多线程服务端

int main()
{
    //服务端的基本创建流程
    //创建套接字socket -> 绑定服务器的ip地址和端口号(需要选择协议族 数据传输的方式【面向连接的或者面向消息的】 端口号) -> 监听listen -> 接受客户端连接请求accept -> 数据传输 read/write -> 关闭套接字 close
    
    //套接字的创建  服务端套接字  该套接字主要用于监听客户端的连接请求，并不直接用于与客户端进行连接 后续将由accept函数创建专门用于与客户端连接的套接字
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);  //创建成功则返回0  失败返回-1
    if( listen_fd == -1)
    {
        perror("socket create fail");
        exit(-1);
    }

    //通过sockaddr_in结构体设置服务端的ip和端口号 设置完之后使用bind函数进行绑定
    sockaddr_in serveraddr;
    std::memset(&serveraddr,0,sizeof(serveraddr));  //千万不要忘记置零   消除填充字节的垃圾值 提供确定性的初始状态 避免因未初始化字段导致的奇怪错误
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);  
    /*也可以通过inet_pton函数绑定服务端ip
    char serip[] = "192.168.20.45";
    inet_pton(AF_INET, serip, &(serveraddr.sin_addr.s_addr));   //inet_pton(listen_fd, "192.168.20.45", &(serveraddr.sin_addr.s_addr));
    */
    serveraddr.sin_port = htons(6555);  //端口号

    //绑定服务端的ip和端口号
    int ret = bind(listen_fd,(sockaddr *)&serveraddr,sizeof(serveraddr));  //成功返回0  失败返回-1
    if(ret == -1)
    {
        perror("bind is fail");
        exit(-1);
    }

    //监听客户端连接
    int ret = listen(listen_fd, 128);
    if(ret == -1)
    {
        perror("listen is fail");
        exit(-1);
    }

    //接受客户端连接
    sockaddr_in clientaddr;
    socklen_t clientaddrlen = sizeof(clientaddr);
    int accept_fd = accept(listen_fd, (sockaddr *)&clientaddr, &clientaddrlen);
    if(accept_fd == -1)
    {
        perror("accept is fail");
        exit(-1);
    }

    //连接成功之后  可以通过read 和 write 函数进行数据的读写
    //想一下 read操作
    char recv[1024] = {0};
    while (1)
    {
        int readlen = read(accept_fd, recv, sizeof(recv));
        if(readlen > 0)
        {
            std::cout <<"client msg is " << recv << std::endl;
        }
        else if(readlen == -1)
        {
            perror("read error");
        }
        else if(readlen == 0)
        {
            std::cout << "client close" << std::endl;
        }

        char serverMsg[] = "hello i am server";
        write(accept_fd, serverMsg, sizeof(serverMsg));
    }

    return 0;
}
