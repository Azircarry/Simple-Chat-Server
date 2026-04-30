#include "usermodel.hpp"
#include "db.hpp"

bool UserModel::insert(User &user)
{
    //组装SQL语句  插入操作
    char sql[1024] = {0};
    sprintf(sql, "insert into user(name,password,state) value('%s','%s','%s')",
            user.getName().c_str(),user.getPwd().c_str(),user.getState().c_str());

    db dbserve;
    if(dbserve.connection())
    {
        if(dbserve.update(sql))
        {
            //获取插入成功的用户数据生成的主键id  mysql_insert_id(dbserve.getConnection());
            //user表的id设置一下
            user.setId(mysql_insert_id(dbserve.getConnection()));
            return true;
        }
    }
    return false;
}

//通过id来查询数据库中是否存在该用户
User UserModel::queryUser(int id)
{
    //组装SQL语句 查询语句  select * from user where id = id
    char sql[1024] = {0};
    sprintf(sql, "select * from user where id = %d", id);

    db dbserver;
    if(dbserver.connection())
    {
        MYSQL_RES* res = dbserver.query(sql);
        if(res != nullptr)  //连接成功
        {
            MYSQL_ROW row = mysql_fetch_row(res);  //查询一行
            if(row != nullptr)  //查询成功
            {
                User user;
                user.setId(atoi(row[0]));  //转换id为int，从数据库取出的都是字符串  //user.setId(id); 
                user.setName(row[1]);
                user.setPwd(row[2]);
                user.setState(row[3]);
                mysql_free_result(res);  //释放结果集资源
                return user;
            }
        }
    }
    return User();
}

//更新用户状态 online 或者 offline
bool UserModel::updateState(User &user)
{
    //update user set state = user.getState() where id = user.getId()
    char sql[1024] = {0};
    sprintf(sql, "update user set state = '%s' where id = %d",
            user.getState().c_str(), user.getId());
    db dbserver;
    if(dbserver.connection())
    {
        dbserver.update(sql);
        return true;
    }
    return false;
}

//将所有用户的状态全部重置为offline
void UserModel::resetState()
{
    db dbserver;
    char sql[1024] = {0};
    sprintf(sql, "update user set state = 'offline' where state = 'online'");
    if(dbserver.connection())
    {
        dbserver.update(sql);
    }
}