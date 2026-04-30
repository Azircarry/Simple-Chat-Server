#ifndef GROUPMODEL_H
#define GROUPMODEL_H
#include "group.hpp"
#include <vector>
//allgroup 表操作类
class groupModel
{
public:
    // 创建群组
    bool createGroup(group& group);
    // 加入群组
    void addGroup(int userid, int groupid, std::string role);
    // 查询用户所在群组信息
    std::vector<group> queryGroup(int userid);
    // 查询用户所在某一个群组的其他群组成员id
    std::vector<int> queryGroupUser(int userid,int groupid);

};

#endif
/*
allgroup 表
+-----------+--------------+------+-----+---------+----------------+
| Field     | Type         | Null | Key | Default | Extra          |
+-----------+--------------+------+-----+---------+----------------+
| id        | int          | NO   | PRI | NULL    | auto_increment |
| groupname | varchar(50)  | NO   |     | NULL    |                |
| groupdesc | varchar(200) | YES  |     |         |                |
+-----------+--------------+------+-----+---------+----------------+

*/