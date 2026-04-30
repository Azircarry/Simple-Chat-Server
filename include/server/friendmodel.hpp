#ifndef FRIENDMODEL_H
#define FRIENDMODEL_H

#include <string>
#include <vector>
#include "user.hpp"
//friendid表操作类

class friendModel
{
public:
    //插入操作  userid 和 friendid 成为好友
    void insert(int userid, int friendid);

    //查询操作  查询userid用户的现有好友
    std::vector<User> query(int userid);

};

#endif

/*
mysql> desc friendid;
+----------+------+------+-----+---------+-------+
| Field    | Type | Null | Key | Default | Extra |
+----------+------+------+-----+---------+-------+
| userid   | int  | NO   | PRI | NULL    |       |
| friendid | int  | NO   | PRI | NULL    |       |
+----------+------+------+-----+---------+-------+
*/