#include "db.hpp"
#include <iostream>
#include <muduo/base/Logging.h>
//MySQL配置
std::string ip = "127.0.0.1";
//char ipaddr[] = "127.0.0.1";
std::string username = "root";
std::string dbname = "chat";
std::string password = "123456";
unsigned int port = 3306;

// 初始化MySQL数据库连接
db::db()
{
    _cnn = mysql_init(nullptr);
}

//关闭数据库连接
db::~db()
{
    if( _cnn != nullptr )
        mysql_close(_cnn);
}

//数据库配置文件读取
/*
bool db::getMySQLConf()
{
    FILE *pf = fopen("mysql.ini","r");
    if( pf == nullptr)
    {
        std::cout << "mysql.ini is not exist!..." << std::endl;
    }

    while( !feof(pf) )
    {

    }
   
}
*/


//连接数据库
bool db::connection()
{
    //返回值为NULL时 说明连接失败
    MYSQL *p = mysql_real_connect(_cnn, ip.c_str(), username.c_str(), password.c_str(), dbname.c_str(), port, NULL, 0);
    if( p != nullptr)
    {
        //C和C++代码默认的编码字符是ASCII,如果不设置，从MySQL上拉下来的中文显示？
        mysql_query(_cnn, "set names gbk");
        LOG_INFO << "MySQL connection is success! ";
    }
    else
    {
        LOG_INFO << "MySQL connection is fail! ";
    }
    return p;
}

//更新操作  包含增删改操作
bool db::update(const std::string sql)
{
    //更新成功则返回0
    if(mysql_query(_cnn, sql.c_str()))
    {
        std::cout << __FILE__ << " " << __LINE__ << " "
                  << sql << "更新失败！..." << std::endl;
        return false;
    }else
    {
        return true;
    }
}

//查询操作  select
MYSQL_RES *db::query(const std::string sql)
{
    //查询成功则返回0
    if(mysql_query(_cnn, sql.c_str()))
    {
        std::cout << __FILE__ << " " << __LINE__ << " "
                  << sql << "查询失败！..." << std::endl;
        return nullptr;
    }
    return mysql_use_result(_cnn);
}

//获取数据库连接
MYSQL *db::getConnection()
{
    if( _cnn != nullptr)
        return _cnn;
}
 