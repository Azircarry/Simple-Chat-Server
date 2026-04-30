#include "offlinemessage.hpp"
#include "db.hpp"

//将离线消息插入到offlinemessage表中
void offlineMseeage::insert(int userid, std::string message)
{
    db dbserver;

    //组装sql语句
    char sql[1024] = {0};
    sprintf(sql, "insert into offlinemessage(userid,message) values('%d','%s')", userid, message.c_str());

    if(dbserver.connection())
    {
        dbserver.update(sql);
    }
}

//查询offlinemessage表中的离线消息
std::vector<std::string> offlineMseeage::query(int userid)
{
    db dbserver;
    std::vector<std::string> vec;
    // 组装sql语句
    char sql[1024] = {0};
    sprintf(sql, "select message from offlinemessage where userid = %d", userid);   //只查询message列

    if(dbserver.connection())
    {
        MYSQL_RES* res = dbserver.query(sql);
        MYSQL_ROW row;
        row = mysql_fetch_row(res);
        while(row != nullptr)
        {
            vec.push_back(row[0]);
        }
    }
}

//删除offlinemessage表中的离线消息
void offlineMseeage::del(int userid)
{
    db dbserver;
    char sql[1024] = {0};
    sprintf(sql, "delete from offlinemessage where userid = '%d'", userid);
    if(dbserver.connection())
    {
        dbserver.update(sql);
    }
}