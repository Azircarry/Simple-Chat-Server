/*
muduo网络库提供了两个主要的类
TcpServer ： 用于编写服务器程序的
TcpClient ： 用于编写客户端程序的

epoll+线程池
好处：将网络I/O代码 和 业务代码 分开了
                    用户只需要关注业务代码的实现
业务代码：用户的连接与断开  用户的可读写事件
*/

#include <muduo/net/TcpServer.h>
#include <muduo/net/EventLoop.h>
#include <iostream>
#include <functional>
#include <string>

using namespace std;
using namespace muduo;
using namespace muduo::net;
using namespace placeholders;
/*
基于muduo网络库开发服务器程序
1.组合TcpServer对象
2.创建EventLoop事件循环对象的指针
3.明确TcpServer构造函数需要什么参数，输出ChatServer的构造函数
4.在当前服务器类的构造函数当中，注册处理连接的回调函数和处理读写事件的回调函数  【用户只需要编写这部分业务代码】
5.设置合适的服务端线程数量，muduo库会自己分配I/O线程和worker线程
*/
class chatServer
{
public:
    chatServer(EventLoop* loop,   //事件循环
            const InetAddress& listenAddr,  // ip+port
            const string& nameArg)  //服务器的名字
            :_server(loop,listenAddr,nameArg)
            ,_loop(loop)
    {
        //给服务器注册用户连接的创建和断开回调
        _server.setConnectionCallback(std::bind(&chatServer::onConnect, this,std::placeholders::_1));
        // 给服务器注册用户读写事件回调
        _server.setMessageCallback(std::bind(&chatServer::onMessage,this,_1,_2,_3));
        // 设置服务器的线程数 1个网络I/O线程  3个worker线程
        _server.setThreadNum(4);
    }

    void start()
    {
        _server.start();
    }

private:
    //专门处理用户连接的创建和断开
    void onConnect(const TcpConnectionPtr& conn)
    {
        if(conn->connected())
        {
            cout << conn->peerAddress().toIpPort() << "--> " << conn->localAddress().toIpPort() << endl;
            cout << "state online" << endl;
        }
        else
        {
            cout << conn->peerAddress().toIpPort() << "--> " << conn->localAddress().toIpPort() << endl;
            cout << "state offline" << endl;
            conn->shutdown();  //相当于 close(fd)
        }
        }
    //专门处理用户的读写事件
    void onMessage(const TcpConnectionPtr& conn,   //连接
                                Buffer* buffer,      //缓冲区
                                Timestamp time)   //接受数据发送的时间信息
    {
        //是一个指向 muduo::net::Buffer 对象的指针，用于暂存客户端发送的数据。
		//Muduo 采用 非阻塞、事件驱动的方式，当客户端发送数据时，数据先被读入 Buffer 中，之后由用户注册的回调函数（例如onMessage）来处理。
        //retrieveAllAsString()把缓冲区中的所有可读数据提取为一个 std::string，然后清空缓冲区。
        string buf = buffer->retrieveAllAsString();
        cout << "recv data:" << buf << "time:" << time.toString() << endl;
        conn->send(buf); //原封不动发回buf
    }

        muduo::net::TcpServer _server;   // #1
        muduo::net::EventLoop *_loop;    // #2

};

int main()
{
    EventLoop loop;
    InetAddress addr("192.168.20.45", 6700);
    chatServer server(&loop,addr,"muduo服务器");
    server.start();
    loop.loop();
    return 0;
}