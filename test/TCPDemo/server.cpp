#include <iostream>
#include <sys/socket.h>   //socket() bind() listen() accept() connect()
#include <netinet/in.h>   //struct sockaddr_in, INADDR_ANY,  htons()  ntohs()  htonl()  ntohl()   
                            /*
                            htons()：16 位主机字节序转网络字节序（用于端口）。   h:host 本机  n:network
                            htonl()：32 位主机字节序转网络字节序（用于 IP）。    l:long  s:short
                            ntohs()：16 位网络字节序转主机字节序。
                            ntohl()：32 位网络字节序转主机字节序。
                            */
#include <arpa/inet.h>    //inet_pton()：将点分十进制字符串转为二进制网络字节序。  IP地址转化函数
                          //inet_ntop()：将二进制网络字节序转为点分十进制字符串。  IP地址转化函数
#include <cstring>
#include <unistd.h>       //read()  write() close()

#if 1
int main()
{
    //1.创建socket   【socket()函数：创建套接字，返回文件描述符】
    //地址族为AF_INET 表示使用IPv4协议
    //套接字类型为SOCK_STREAM 表示使用 流式套接字
    //协议号为0  表示让内核根据前两个参数选择默认协议  这里是TCP协议
    int listen_fd = ::socket(AF_INET, SOCK_STREAM, 0);   //创建成功的话，返回一个正整数   ::表示全局作用域
    if (listen_fd < 0)
    {
        std::cerr << "socket error" << std::endl;
        return -1;          
    }
    else
    {
        std::cout << "socket success!" << std::endl;
    }

    /*
     *  2.绑定/命名 socket: 
     *  struct sockaddr_in 用于指定服务器的地址和端口。
     *  INADDR_ANY 让服务器绑定到所有可用的网络接口（即可以接受任何 IP 地址的连接）。
     *  使用 bind 函数将套接字与指定的 IP 地址和端口绑定。
     *  如果 bind 返回 -1，表示绑定失败，输出错误信息并退出程序。
    */
    sockaddr_in addr;  //网络编程中的许多函数（如 bind()、connect()、accept()）都需要指定本机或对端的 IP 地址和端口。为了统一处理 IPv4 和 IPv6 地址，这些函数的参数类型是通用的 struct sockaddr *。但对于 IPv4，我们通常使用更具体的 struct sockaddr_in 来填充地址信息，然后强制转换为 struct sockaddr * 传入
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;    //绑定本机所有网卡  即不管客户端从哪个网卡（有线、无线、虚拟网卡）发来连接，都接收
    addr.sin_port = htons(8080);    //网络传输统一使用大端序  htons函数负责将主机字节序转换为网络字节序(大端序)
    int ret = bind(listen_fd, (sockaddr*)&addr, sizeof(addr));
    if(ret == -1)
    {
        std::cerr << "bind error" << std::endl;
        return -1;    
    }
    else
    {
        std::cout << "bind success!" << std::endl;
    }


    /*
     *  3.监听连接
     *  listen 函数使套接字进入监听状态，准备接收来自客户端的连接请求。
     *  第二个参数 8 指定了连接队列的最大长度，即最多可以有 8 个连接请求排队等待处理。
     *  如果 listen 返回 -1，表示监听失败，输出错误信息并退出程序。
    */
    ret = listen(listen_fd, 8);
    if(ret == -1)
    {
        std::cerr << "listen error" << std::endl;
        return -1;    
    }
        else
    {
        std::cout << "listen success!" << std::endl;
    }


    /*
     * 4.接收客户端连接
     *  使用 accept 函数接受客户端的连接请求，accept 返回一个新的套接字 cfd，用于与客户端通信。
     *  clientaddr 用于存储客户端的地址信息。
     *  如果 accept 返回 -1，表示接收连接失败，输出错误信息并退出程序。
    */
    sockaddr_in clientaddr;
    socklen_t len = sizeof(clientaddr);
    int cfd = accept(listen_fd, (sockaddr *)&clientaddr, &len);
    if(cfd == -1)
    {
        std::cout << "accept error" << std::endl;
        return -1;
    }

    /*
     * 5. 输出客户端的信息
     *  inet_ntop 函数将客户端的 IP 地址从网络字节序转换为点分十进制字符串格式，并输出。
     *  ntohs 函数将客户端的端口号从网络字节序转换为主机字节序，并输出。
    */
    char clientip[16];
    //将二进制ip地址转换为点分十进制字符串，并保存在clientip中
    inet_ntop(AF_INET, &clientaddr.sin_addr.s_addr, clientip, sizeof(clientip)); 
    unsigned short clientPort = ntohs(clientaddr.sin_port);
    std::cout << "client ip is " << clientip << " " << "client port is " << clientPort << std::endl;

    /*
     * 6. 与客户端通信
    */
    char recvBuf[1024];
    while (true)
    {

        int num = read(cfd, recvBuf, sizeof(recvBuf));
        if(num == -1)
        {
            std::cout << "error" << std::endl;
        }
        else if(num > 0)  
        {
            std::cout << "client data is" << recvBuf << std::endl;
        }
        else if(num == 0)  //客户端断开连接
        {
            std::cout << "client closed..." << std::endl;
            break;
        }


        char data[] = "hello, i am server";
        write(cfd, data, strlen(data));
    }

    //7.关闭文件描述符
    close(cfd);
    close(listen_fd);

    return 0;
}
#endif


/*
当格式化的数据在两台使用不同字节序的主机之间直接传递时，接收端必然会错误的解释。
解决问题的方法是：发送端总是把要发送的数据转换成大端字节序数据后再发送，而接收端知道对方传送过来的数据总是采用大端字节序，
所以接收端可以根据自身采用的字节序决定是否对接收到的数据进行转换（小端机转换，大端机不转换)。

网络字节序是TCP IP中规定好的一种数据表示格式，它与具体的CPU类型、操作系统等无关，
从而可以保证数据在不同主机之间传输时能够被正确解释，网络字节顺序采用大端排序方式。

BSD Socket提供了封装好的转换接口，方便程序员使用。
包括从主机字节序到网络字节序的转换函数: htons,htonl;
    从网络字节序到主机字节序的转换函数: ntohs、ntohl。

*/


/*
    #include <arpa/inet.h>
    // p:点分十进制的IP字符串，n:表示network，网络字节序的整数
    int inet_pton(int af, const char *src, void *dst);
        af: 地址族： AF_INET  AF_INET6
        src: 需要转换的点分十进制的IP字符串
        dst: 转换后的结果保存在这个里面
 
    // 将网络字节序的整数，转换成点分十进制的IP地址字符串
    const char *inet_ntop(int af, const void *src, char *dst, socklen_t size);
        af: 地址族： AF_INET  AF_INET6
        src: 要转换的ip的整数的地址
        dst: 转换成IP地址字符串保存的地方
        size：第三个参数的大小（数组的大小）
        返回值：返回转换后的数据的地址（字符串），和 dst 是一样的
*/
 
/*
#include <stdio.h>
#include <arpa/inet.h>

int main() 
{
    union test
    {
        int value;
        char p[sizeof(int)];
    };
    test t;
    t.value = 0x12345678;
    if( t.p[0] == 0x12 )
    {
        std::cout << "大端字节序" << std::endl;   //高地址存低位  低地址存高位
    }
    else
    {
         std::cout << "小端字节序" << std::endl;   //高地址存高位  低地址存低位 【经测试 本机是小端字节序】
    }

    // 创建一个ip字符串, 点分十进制的IP地址字符串
    char buf[] = "192.168.1.0";
    unsigned int num = 0;
 
    // 将 点分十进制的IP字符串 转换成 网络字节序的整数
    inet_pton(AF_INET, buf, &num);
    unsigned char *p = (unsigned char *)&num;
    printf("%d %d %d %d\n", *p, *(p+1), *(p+2), *(p+3));
    std::cout << num << std::endl;
    unsigned int host_num = ntohl(num);   // 转换为小端（主机字节序）
    std::cout << host_num << std::endl;   // 输出 3232235776

    // 将 网络字节序的IP整数 转换成 点分十进制的IP字符串
    char ip[16] = ""; //字符串 IP 地址四段，每段最多三个字节，加上3个“.”，再加一个字符串结束符
    const char * str =  inet_ntop(AF_INET, &num, ip, 16);
    printf("str : %s\n", str);
    printf("ip : %s\n", ip);
    printf("%d\n", ip == str);
 
    return 0;
}
*/
