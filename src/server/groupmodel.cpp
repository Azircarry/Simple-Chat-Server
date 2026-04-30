#include "groupmodel.hpp"
#include "db.hpp"

//创建群组
bool groupModel::createGroup(group &group)
{
    db dbserver;
    char sql[1024] = {0};
    sprintf(sql, "insert into allgroup(groupname,groupdesc) values(%s,%s)", group.getName().c_str(), group.getDesc().c_str());
    if(dbserver.connection())
    {
        if(dbserver.update(sql))
        {
            group.setId(mysql_insert_id(dbserver.getConnection()));
            return true;
        }
    }
    else
    {
        return false;
    }
}

// 加入群组
void groupModel::addGroup(int userid, int groupid, std::string role)
{
    db dbserver;
    char sql[1024] = {0};
    sprintf(sql, "insert into groupuser(groupid,userid,grouprole) values(%d,%d,%s)", groupid, userid, role.c_str());
    if(dbserver.connection())
    {
        dbserver.update(sql);
    }
}

// 查询用户所在群组信息
std::vector<group> groupModel::queryGroup(int userid)
{
    db dbserver;
    std::vector<group> groupVec;
    char sql[1024] = {0};
    sprintf(sql, "select a.id,a.groupname,a.groupdesc from allgroup as a inner join groupuser as b on a.id=b.groupid where userid=%d",userid);
    if (dbserver.connection())
    {
        MYSQL_RES *res = dbserver.query(sql);
        if(res!=nullptr)
        {
            MYSQL_ROW row;
            while((row = mysql_fetch_row(res))!=nullptr)
            {
                group group;
                group.setId(atoi(row[0]));
                group.setName(row[1]);
                group.setDesc(row[2]);
                groupVec.push_back(group);
            }
            mysql_free_result(res);
            //return groupVec; //如果只查找用户所加入的群组信息 在这里就可以返回了
        }
    }

    //查找userid加入的所有群组中的用户信息
    for(group& group : groupVec)
    {
        sprintf(sql, "select a.id,a.name,a.state,b.grouprole from user as a inner join groupuser as b on a.id=b.userid where b.groupid=%d",group.getId());
        MYSQL_RES *res = dbserver.query(sql);
        if(res != nullptr)
        {
            MYSQL_ROW row;
            while((row = mysql_fetch_row(res))!=nullptr)
            {
                groupuser groupUser;
                groupUser.setId(atoi(row[0]));
                groupUser.setName(row[1]);
                groupUser.setState(row[2]);
                groupUser.setRole(row[3]);
                group.getUser().push_back(groupUser);
            }
        }
    }

    return groupVec;
}

// 查询用户所在某一个群组的其他群组成员id
// 根据指定的groupid查询群组用户id列表，除userid自己，主要用于 群聊业务给群组其他成员群发消息。
std::vector<int> groupModel::queryGroupUser(int userid,int groupid)
{
    db dbserver;
    char sql[1024] = {0};
    sprintf(sql, "select userid from groupuser where groupid=%d and userid!=%d", groupid,userid);
    if(dbserver.connection())
    {
        MYSQL_RES *res = dbserver.query(sql);
        if(res != nullptr)
        {
            MYSQL_ROW row;
            std::vector<int> useridVec;
            while ((row = mysql_fetch_row(res)) != nullptr)
            {
                useridVec.push_back(atoi(row[0]));
            }
            return useridVec;
        }
    }
}