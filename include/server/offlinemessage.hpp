#ifndef OFFLINEMESSAGE_H
#define OFFLINEMESSAGE_H

#include <string>
#include <vector>
//离线数据表操作类
//提供offlinemessage表的各种操作接口
//与usermodel类 类似  同样使用自定义的数据库操作类db类 来实现 各个接口函数

class offlineMseeage
{
public:
    //将离线消息插入到offlinemessage表中
    void insert(int userid, std::string message);

    //查询offlinemessage表中的离线消息
    std::vector<std::string> query(int userid);      //void query(int userid);

    //删除offlinemessage表中的离线消息
    void del(int userid);
};
#endif
/*
mysql> desc offlinemessage;
+---------+--------------+------+-----+---------+-------+
| Field   | Type         | Null | Key | Default | Extra |
+---------+--------------+------+-----+---------+-------+
| userid  | int          | NO   |     | NULL    |       |
| message | varchar(500) | NO   |     | NULL    |       |
+---------+--------------+------+-----+---------+-------+
*/
