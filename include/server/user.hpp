#ifndef USER_H
#define USER_H
#include <string>

//为user表设计相应类
/*
User 类作用概括：

ORM 映射作用
该类是对数据库 User 表的一个对象化表示（Object-Relational Mapping）。
将数据库中的一条用户记录封装成一个 C++ 对象，便于在程序中操作。

属性封装
类中包含如下用户信息字段：

id: 用户编号
name: 用户名
password: 用户密码
state: 用户状态（如 "online" / "offline"）
基本接口功能
提供了以下功能函数：

构造函数（支持默认值）
setXXX() 设置各字段值
getXXX() 获取各字段值

项目中的实际用途
基于 Muduo 的聊天服务器项目中：
用户数据从数据库中查询出来后，可以封装成 User 类对象；
在业务逻辑中传递用户信息时，使用 User 类便于管理；
与数据库交互模块（如 DAO 类）进行数据传递、封装与解封装；
便于将用户信息序列化为 JSON 数据发送到客户端。
*/
class User
{
public:
    User(int id = 1, std::string name = " ", std::string pwd = " ", std::string state = "offline")
        : _id(id)
        , _name(name)
        , _password(pwd)
        , _state(state)
    { }


    void setId(int id) { _id = id; }
    void setName(std::string name) { _name = name; }
    void setPwd(std::string password) { _password = password; }
    void setState(std::string state) { _state = state; }

    int getId() { return _id; }
    std::string getName() { return _name; }
    std::string getPwd() { return _password; }
    std::string getState() { return _state; }

private:
    int _id;
    std::string _name;
    std::string _password;
    std::string _state;
};

#endif