#ifndef GROUPUSER_H
#define GROUPUSER_H
#include <string>
#include "user.hpp"
class groupuser : public User
{
public:
//群组用户，多了个role角色信息，从User类直接继承，复用User的其他信息
//对应groupuser表，但是光是这张表不够，还要联表查询，所以继承User类。
    void setRole(std::string role) { role = role; };

    std::string getRole() { return role; };

private:
    std::string role;
};

#endif