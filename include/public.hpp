#ifndef PUBLIC_H
#define PUBLIC_H

enum MsgType
{
    LOGIN_MSG = 1,    // 登录消息
    REG_MSG,          // 注册消息
    REG_MSG_ACK,      // 注册响应消息
    LOGIN_MSG_ACK,    // 登录响应消息
    ONE_CHAT_MSG,     // 一对一聊天消息
    ADD_FRIEND_MSG,   // 添加好友业务
    CREATE_GROUP_MSG, // 创建群组业务
    ADD_GROUP_MSG,    // 加入群组业务
    GROUP_CHAT_MSG    // 群组聊天业务
};

#endif

/*
注册用户
{"msgid":2,"name":"azir","password":"1023"}
{"msgid":2,"name":"Aatrox","password":"123456"}

登录
{"msgid":1,"id":7,"password":"123456"}
{"msgid":1,"id":8,"password":"1023"}
*/