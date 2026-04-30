#include "chatserver.hpp"
#include <iostream>
#include <signal.h>
#include "chatservice.hpp"
//服务端中断  ctrl+c
void resetHandler(int)
{
    ChatService::getInstance()->reset();
    exit(0);
}

int main()
{
    signal(SIGINT,resetHandler);
    EventLoop loop;
    InetAddress addr("127.0.0.1", 6000);
    ChatServer server(&loop, addr, "chat");
    //开启事件循环
    server.start();
    loop.loop();

    return 0;
}
