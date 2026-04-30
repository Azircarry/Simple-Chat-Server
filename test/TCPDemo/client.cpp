#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>

int main()
{
    //1. 创建socket套接字
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    //2. 连接 connect   
    //连接服务器端  设置服务器的ip和端口port
    sockaddr_in serveraddr;
    serveraddr.sin_family = AF_INET;
    //设置服务端的ip 
    //serveraddr.sin_addr.s_addr应设置为一个网络字节序的ip  
    //所以需要使用 inet_pton 函数将 点分十进制的ip 转换为 网络字节序(大端字节序)
    inet_pton(AF_INET, "192.128.10.100", &serveraddr.sin_addr.s_addr);
    //设置服务器的端口port
    serveraddr.sin_port = htons(8080);
    //连接服务器
    int ret = connect(sockfd, (sockaddr*)&serveraddr, sizeof(serveraddr));  //返回0 表明连接成功  返回-1 表明连接失败 
    if(ret == -1)
    {
        std::cout << "connect fail" << std::endl;
        return -1;
    }

    //3.通信
    char recvBuf[1024];
    while(true)
    {

        //
        char data[] = "hello, i am client";
        //通过write函数发送消息到服务端
        write(sockfd, data, strlen(data));

        int len = read(sockfd, recvBuf, sizeof(recvBuf));
        if(len == -1)
        {
            std::cout << "read fail" << std::endl;
            return -1;
        }
        else if(len > 1)
        {
            std::cout << recvBuf << std::endl;
        }
        else if(len == 0)
        {
            std::cout << "server close..." << std::endl;
            break;
        }

    }

    close(sockfd);
    return 0;
}