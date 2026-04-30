#include "user.hpp"
#include "group.hpp"
#include "groupuser.hpp"
#include <vector>
#include <sys/socket.h>


int main(int agrc, char **agrv)
{
    //记录当前系统登录的用户信息
    User g_currentUser;

    //记录当前登录用户的好友列表信息
    std::vector<User> g_currentUserFriendList;

    //记录当前登录用户的群组列表信息
    std::vector<group> g_currentUserGroupList;


}
