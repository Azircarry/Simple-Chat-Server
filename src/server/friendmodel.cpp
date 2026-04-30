#include "friendmodel.hpp"
#include "db.hpp"
//插入操作  userid 和 friendid 成为好友
void friendModel::insert(int userid, int friendid)
{
    db dbserver;
    char sql[1024] = {0};
    sprintf(sql, "insert into friendid(userid,friendid) values('%d','%d')", userid, friendid);
    if(dbserver.connection())
    {
        dbserver.update(sql);
    }
}

//查询操作  查询userid用户的现有好友
std::vector<User> friendModel::query(int userid)
{
    db dbserver;
    std::vector<User> vecuser;
    char sql[1024] = {0};
    //连表查询  friendid表中只存放着userid和其好友的friendid  还需要借助user表来获取friendid的具体信息 因此需要使用连表查询
    //sprintf(sql, "select friendid from friendid where id=%d", userid);
    sprintf(sql, "select a.id,a.name,a.state from user as a inner join friendid as b on a.id=b.friendid where id=%d", userid);

    if(dbserver.connection())
    {
        MYSQL_RES* res = dbserver.query(sql);
        if(res != nullptr)
        {
            MYSQL_ROW row;
            while((row = mysql_fetch_row(res)) != nullptr)
            {
                User user;
                user.setId(atoi(row[0]));  // id
                user.setName(row[1]);      // name
                user.setState(row[2]);     // state
                vecuser.push_back(user);
            }
            mysql_free_result(res);
        }
    }
    return vecuser;
}