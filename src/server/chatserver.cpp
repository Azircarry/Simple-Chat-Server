#include "chatserver.hpp"
#include <iostream>
#include <json.hpp>
using json = nlohmann::json;
#include "chatservice.hpp"

// 初始化聊天服务器对象
ChatServer::ChatServer(EventLoop *loop,       // 循环事件
            const InetAddress &listenAddr,    // ip+port
            const string &nameArg)            // 服务器的名字  
            : _server(loop,listenAddr,nameArg)
            , _loop(loop)
{
    //注册连接回调
    _server.setConnectionCallback(std::bind(&ChatServer::onConnection, this, std::placeholders::_1));
    
    //注册消息回调
    _server.setMessageCallback(std::bind(&ChatServer::onMessage, this, std::placeholders::_1, 
                                std::placeholders::_2, std::placeholders::_3));
    
    //设置线程数量
    _server.setThreadNum(4);
}

//服务器开启服务
void ChatServer::start()
{
    _server.start();
}

//上报连接相关信息的回调函数   处理用户的连接创建和断开
void ChatServer::onConnection(const TcpConnectionPtr &cnn)
{
    //客户端断开连接
    if(!cnn->connected())
    {
        //客户端断开  该函数用于修改用户状态
        ChatService::getInstance()->clientCloseException(cnn);

        cnn->shutdown(); // 连接断开则关闭socket_fd 不能只关闭连接，用户的连接状态也要修改
    }
}

//上报读写事件的回调函数  处理用户的读写事件
void ChatServer::onMessage(const TcpConnectionPtr& cnn,
                            Buffer* buffer,
                            Timestamp time)
{
    //如何将网络模块收到的消息派发到服务模块？
    /*
    将网络缓冲区中的数据读取为字符串。
    使用 json.hpp 将字符串反序列化成 JSON 对象。
    通过消息中的 "msgid" 字段，调用业务层 ChatService 获取对应的消息处理函数（回调）。
    执行该消息处理函数，完成具体的业务逻辑处理。
    */
    std::string buf = buffer->retrieveAllAsString();    //将网络缓冲区中的数据读取为字符串。
    json js = json::parse(buf);    // 使用 json.hpp 将字符串反序列化成 JSON 对象    msgid业务标识
    
    //达到的目的：实现网络模块和业务模块的完全解耦
    //通过js[msgid]来获取一个 业务处理器handler  根据这个业务处理器可以给它传入cnn js time等参数
    //这里应该有一个接收回调函数的函数  用来根据不同的msgid来对相应的函数进行回调  回调函数实现具体的业务(比如登录、注册)
    msgHandler msghandler = ChatService::getInstance()->getHandler(js["msgid"].get<int>());     //json js = {{"msgid", 123}};
                                                                                                //int id = js["msgid"].get<int>();   // id = 123
    msghandler(cnn, js, time);
}

/*
ChatServer.cpp 作用与关键点概括

构造函数初始化
初始化 Muduo 的 TCP 服务器对象 _server 和事件循环 _loop。
注册回调函数：
onConnection 处理连接建立与断开；
onMessage 处理客户端消息。
设置线程数为4，支持多线程处理网络事件。

启动服务
start() 调用 Muduo 的 _server.start() 启动监听和事件循环。

连接回调 onConnection
判断客户端是否断开连接，断开时调用 conn->shutdown() 关闭连接。

消息回调 onMessage
将网络缓冲区中的数据读取为字符串。
使用 json.hpp 将字符串反序列化成 JSON 对象。
通过消息中的 "msgid" 字段，调用业务层 ChatService 获取对应的消息处理函数（回调）。
执行该消息处理函数，完成具体的业务逻辑处理。


作用总结
这段代码实现了聊天服务器的核心网络处理逻辑，做到：
网络层与业务层解耦：网络部分只负责收发和解析数据，业务处理由 ChatService 中注册的处理器完成。
灵活消息分发：根据 JSON 中的 msgid 动态调用对应业务处理函数，实现消息驱动机制。
高效异步处理：基于 Muduo 多线程事件循环模型，支持高并发网络请求。
*/
