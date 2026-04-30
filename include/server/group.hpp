#ifndef GROUP_H
#define GROUP_H
#include <string>
#include <vector>
#include "groupuser.hpp"
class group
{
public:
    group(int id = -1,std::string name =" ", std::string desc = " ")
        : id(id)
        , name(name)
        , desc(desc)
    {}

    void setId(int id) { this->id = id; }
    void setName(std::string name) { this->name = name; }
    void setDesc(std::string desc) { this->desc = desc; }

    int getId() { return this->id; }
    std::string getName() { return name; }
    std::string getDesc() { return desc; }

    std::vector<groupuser> &getUser() { return groupUserVec; }

private:
    int id;  //群组id
    std::string name; //群组名称
    std::string desc; //群组描述
    std::vector<groupuser> groupUserVec;  //群组中的成员用户
};

#endif