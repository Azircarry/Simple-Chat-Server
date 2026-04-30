#ifndef DB_H
#define DB_H

#include <mysql/mysql.h>
#include <string>

//数据库操作类
class db
{
public:
    // 初始化MySQL数据库连接
    db();
    
    //关闭数据库连接
    ~db();

    //数据库配置文件读取
    //bool getMySQLConf();

    //连接数据库  
    bool connection();

    //增删改操作
    bool update(const std::string sql);

    //查询操作  select
    MYSQL_RES *query(const std::string sql);

    //获取数据库连接
    MYSQL *getConnection();

private:
    MYSQL *_cnn;  
    // std::string _ip;   //MySQL服务器ip地址
    // std::string _username; //MySQL登录用户名称  
    // std::string _password; //登录密码
    // std::string _dbname;   //数据库名称
    // unsigned _port; // MySQL服务器端口
};

#endif