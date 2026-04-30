#ifndef USERMODEL_H
#define USERMODEL_H

#include "user.hpp"
//user表的数据操作类  
//提供user表的各种操作接口 
//具体 通过自定义的数据库操作类db 来实现各个接口函数
class UserModel
{
public:
    //user表的增加方法  插入一个新用户user
    bool insert(User &user);

    //通过id来查询数据库中是否存在该用户
    User queryUser(int id);

    //更新用户状态 online 或者 offline
    bool updateState(User &user);

    //将所有用户的状态进行重置  直接修改user表
    void resetState();
};

#endif