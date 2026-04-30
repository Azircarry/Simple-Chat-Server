#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <muduo/net/TcpServer.h>
#include <muduo/net/EventLoop.h>

using namespace muduo;
using namespace muduo::net;
//聊天服务器的主类
class ChatServer
{
public:
    //初始化聊天服务器对象
    ChatServer(EventLoop *loop,               // 循环事件
               const InetAddress &listenAddr, // ip+port
               const string &nameArg);        // 服务器的名字  

    //服务器开启服务
    void start();

private:
    //上报连接相关信息的回调函数   处理用户的连接创建和断开
    void onConnection(const TcpConnectionPtr &cnn);

    //上报读写事件的回调函数  处理用户的读写事件
    void onMessage(const TcpConnectionPtr& cnn,
                            Buffer* buffer,
                            Timestamp time);
    TcpServer _server;   //组合的muduo库，实现服务器功能的类对象
    EventLoop* _loop;    //指向事件循环对象的指针
};
#endif

/*
ChatServer.h 作用及结构概括
类功能
定义了聊天服务器的主类 ChatServer，负责网络服务的初始化、启动和事件处理。

成员变量
_server：muduo::net::TcpServer 对象，负责网络连接管理和服务端监听。
_loop：muduo::net::EventLoop 指针，负责事件循环和调度。

核心接口
构造函数 ChatServer(EventLoop*, const InetAddress&, const string&)：初始化服务器监听地址、名称和事件循环。
start()：启动服务器监听，进入事件循环。

回调函数（私有）
onConnection()：处理客户端连接和断开事件。
onMessage()：处理客户端消息接收事件，进行消息读写。

ChatServer类是整个聊天项目的网络核心，利用 Muduo 库提供的 TCP 服务器功能，封装了网络事件的注册与处理，负责服务器端的网络通信逻辑。
*/
