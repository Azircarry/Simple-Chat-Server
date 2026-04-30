#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
int main()
{
    //对于客户端 创建套接字  然后调用connect函数进行连接  不需要进行bind
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(client_fd == -1)
    {
        perror("socket is fail");
        exit(-1);
    }

    //connect函数 是 客户端用来连接服务端所用的  所以connect函数需要服务端的socketaddr_in
    sockaddr_in serveraddr;
    //char serip[] = "192.168.20.45";
    inet_pton(AF_INET, "192.168.20.45", &serveraddr.sin_addr.s_addr); //inet_pton(AF_INET, serip, &serveraddr.sin_addr.s_addr);
    if(connect(AF_INET,(sockaddr *)&serveraddr,sizeof(serveraddr)) == -1)
    {
        perror("connect");
        exit(-1);
    }

    //连接成功之后 进行读写
    char rec[1024];
    while(true)
    {
        int len = read(client_fd,rec,sizeof(rec));
        if(len == -1)
        {
            perror("read");
            exit(-1);
        }
        else if(len == 0)
        {
            std::cout << "close" << std::endl;
        }
        else if(len > 0)
        {
            std::cout << rec << std::endl;
        }

        
    }
}