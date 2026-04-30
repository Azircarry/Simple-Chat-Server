#include "chatservice.hpp"
#include "public.hpp"
#include <iostream>
using namespace std::placeholders;

// 定义一个接口 用来返回该类的唯一实例对象   线程安全的懒汉式单例实现
ChatService *ChatService::getInstance()
{
    static ChatService chatservice;
    return &chatservice;
}

//构造函数  
//向_msgHandlerMap容器中插入 msgid和对应的业务回调函数
ChatService::ChatService()
{
    //注册业务 
    _msgHandlerMap.insert({ LOGIN_MSG, std::bind(&ChatService::login,this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3)});
    _msgHandlerMap.insert({ REG_MSG, std::bind(&ChatService::reg, this, _1, _2, _3)});
    _msgHandlerMap.insert({ ONE_CHAT_MSG, std::bind(&ChatService::oneChat, this, _1, _2, _3)});
    _msgHandlerMap.insert({ ADD_FRIEND_MSG, std::bind(&ChatService::addFriend, this, _1, _2, _3)});
    _msgHandlerMap.insert({ CREATE_GROUP_MSG, std::bind(&ChatService::creatGroup, this, _1, _2, _3)});
    _msgHandlerMap.insert({ ADD_GROUP_MSG, std::bind(&ChatService::addGroup, this, _1, _2, _3)});
    _msgHandlerMap.insert({ GROUP_CHAT_MSG, std::bind(&ChatService::groupChat, this, _1, _2, _3)});
}

//获取消息id对应的业务处理函数
msgHandler ChatService::getHandler(int msgid)
{
    auto it = _msgHandlerMap.find(msgid);
    if( it == _msgHandlerMap.end() )
    {
        std::cout << "msgid 无效！" << std::endl;
        return nullptr;
    }
    return _msgHandlerMap[msgid]; 
}

//登录业务实现
void ChatService::login(const TcpConnectionPtr& cnn, json& js, Timestamp time)
{
    std::cout << "登录业务" << std::endl;
    int userid = js["id"];
    std::string password = js["password"];
    //获取用户id name password之后  应该在数据库中搜索是否存在此用户 所以要写一个查询函数 query 返回一个User对象
    User user = _usermodel.queryUser(userid);
    if(user.getId() == userid && user.getPwd() == password)
    {
        //考虑另一种情况 用户已经登录了  不能重复登录
        if(user.getState() == "online")
        {
            json response;
            response["msgid"] = LOGIN_MSG_ACK;
            response["errno"] = 2;
            response["errmsg"] = "该用户已经登录，不允许重复登录！";
            cnn->send(response.dump());
        }
        else  //查询成功 该用户存在
        {
            //登录成功 记录用户连接信息
            {
                std::unique_lock<std::mutex> lck(_userCnnMtx);
                _userCnnMap.insert({userid,cnn});
            }

            json response;
            //修改用户状态为online
            user.setState("online");
            _usermodel.updateState(user);

            response["msgid"] = LOGIN_MSG_ACK;
            response["errno"] = 0;
            response["id"] = user.getId();
            response["name"] = user.getName();
            //cnn->send(response.dump());

            //登录成功以后 查看是否有离线消息   离线消息也包含了群组的离线消息
            std::vector<std::string> vec;
            vec = _offlinemsg.query(userid);
            if(!vec.empty())
            {
                response["msg"] = vec;
                _offlinemsg.del(userid);
            }

            //登录之后 查看好友
            std::vector<User> userVec;
            userVec = _friendMode.query(userid);
            if( !userVec.empty() )
            {
                std::vector<std::string> vec;
                for(auto& user:userVec)    //for(User& user:userVec)
                {
                    json js;
                    js["id"] = user.getId();
                    js["name"] = user.getName();
                    js["state"] = user.getState();
                    vec.push_back(js.dump());
                }
                response["friends"] = vec;
            }

            //登陆成功之后 查看该用户所添加的所有群组及群组中的群成员信息
            std::vector<group> groupVec;
            groupVec = _groupModel.queryGroup(userid);
            if(!groupVec.empty())
            {
                std::vector<std::string> groupV;
                for(auto &group : groupVec)
                {
                    json groupjs;
                    groupjs["id"] = group.getId();
                    groupjs["groupname"] = group.getName();
                    groupjs["groupdesc"] = group.getDesc();

                    //群组中的成员用户信息
                    std::vector<std::string> groupUserV;
                    for(auto &user : group.getUser())
                    {
                        json groupUserjs;
                        groupUserjs["userid"] = user.getId();
                        groupUserjs["name"] = user.getName();
                        groupUserjs["state"] = user.getState();
                        groupUserjs["role"] = user.getRole();
                        groupUserV.push_back(groupUserjs.dump());
                    }
                    groupjs["user"] = groupUserV;
                    groupV.push_back(groupjs.dump());
                }
                response["groups"] = groupV;
            }

            cnn->send(response.dump());
        }
    }
    else
    {
        //查询失败 该用户不存在
        json response;
        response["errmsg"] = "该用户不存在！";
        response["errno"] = 1;
        cnn->send(response.dump());
    }
}

//注册业务实现
bool ChatService::reg(const TcpConnectionPtr &cnn, json &js, Timestamp time)
{
    std::cout << "注册业务" << std::endl;
    //设置用户名和密码
    std::string name = js["name"];
    std::string password = js["password"];

    User user;
    user.setName(name);
    user.setPwd(password);

    UserModel usermodel;
    if(usermodel.insert(user))
    {
        //注册成功
        std::cout << "new user create success!" << std::endl;
        json response;
        response["msgid"] = REG_MSG_ACK;
        response["errno"] = 0;
        response["id"] = user.getId();
        cnn->send(response.dump());
        return true;
    }
    else  //注册失败
    {
        json response;
        response["msgid"] = REG_MSG_ACK;
        response["error"] = 1;
        return false;
    }
}

//客户端异常断开   1.将_userCnnMap中的 断开连接的用户id 进行删除  2.修改对应的用户id的状态为offline
void ChatService::clientCloseException(const TcpConnectionPtr &cnn)
{
    User user;
    {//这个最外围的括号 用于互斥锁的释放
        std::unique_lock<std::mutex> lck(_userCnnMtx);
        // 1.将_userCnnMap中的 断开连接的用户id 进行删除
        // 通过cnn找到id  使用迭代器 遍历_userCnnMap
        for (auto it = _userCnnMap.begin(); it != _userCnnMap.end(); it++)
        {
            if(it->second == cnn)
            {
                //从map表中删除用户的连接信息
                user.setId(it->first);
                _userCnnMap.erase(it);
                break;
            }
        }
    }//这个最外围的括号 用于互斥锁的释放 如果不加这个{} 那么就对整个代码段加锁 而实际上我们只需要保证_userCnnMap的线程安全即可
     //lck出了这个右括号之后就会自动析构


    //2.修改对应的用户id的状态为offline
    user.setState("offline");
    _usermodel.updateState(user);
}

//一对一聊天业务实现
void ChatService::oneChat(const TcpConnectionPtr &cnn, json &js, Timestamp time)
{
    //首先考虑一下 一对一聊天 所需要的具体的js组成内容
    /*
    js["msgid"]=ONE_CHAT_MSG;  ONE_CHAT_MSG为5 具体查看public.hpp文件
    js["id"]=sender_id;  //发送者的id
    js["from"]=sender_user; //发送者的name
    js["to"]=accepter_id; //接收者的id
    js["msg"]="**消息";   //发送的具体消息
    根据上述的组成内容 假设 id为13的发送者李斯 向 id为16的接收者商鞅 发送消息 嘛嘛哈哈 
    {"msgid":5,"id":13,"from":"李斯","to":16,"msg":"嘛嘛哈哈"}
    */
    int toid = js["to"];  //获取接收者的id
    //接收者可能处于【在线】或者【离线】状态
    {
        std::unique_lock<std::mutex> lck(_userCnnMtx);
        auto it = _userCnnMap.find(toid);
        //接收者处于在线状态
        if (it != _userCnnMap.end())
        {
            //toid在线，转发消息
            //凡涉及_userConnMap注意线程安全性
            //服务器主动推送原消息给toid用户
            it->second->send(js.dump());
            return;
        }
    }
    //接收者处于离线状态   利用离线数据表来存储离线消息
    _offlinemsg.insert(toid, js.dump());
}

//服务端断开 ctrl+c  将所有在线用户改为离线
void ChatService::reset()
{
    _usermodel.resetState();
}

//添加好友业务实现
void ChatService::addFriend(const TcpConnectionPtr &cnn, json &js, Timestamp time)
{
    //js的组成内容该有什么  本用户id userid   所要添加的好友用户id friendid
    /*
    js["msgid"]=ADD_FRIEND_MSG;    ADD_FRIEND_MSG为6
    js["id"]=userid;
    js["friendid"]=friendid;
    用户1添加用户2为好友 {"msgid":6,"id":1,"friendid":2}
    */
    int userid = js["userid"];
    int friendid = js["friendid"];
    _friendMode.insert(userid, friendid);
}

//创建群组业务
void ChatService::creatGroup(const TcpConnectionPtr &cnn, json &js, Timestamp time)
{
    /*
    CREATE_GROUP_MSG, // 创建群组业务 7
    客户端传给服务端的消息结构应为：
    js["msgid"]=CREATE_GROUP_MSG;
    js["id"]=userid;   //创建群组的用户id userid
    js["groupname"]=groupname;  //所创建的群组的名字
    js["groupdesc"]=groupdesc;  //所创建的群组的简介
    */
    //依据上述的消息结构，可获取如下信息
    int userid = js["id"];   //获取创建群组的用户id userid
    string groupname = js["groupname"];  //获取所要创建的群组名称
    string groupdesc = js["groupdesc"];  //获取所要创建的群组简介

    group group(-1,groupname,groupdesc);
    if(_groupModel.createGroup(group)) 
    {
        //群组创建成功的话，还要将该用户id userid 和 创建成功的群组id groupid 存入groupuser表中
        _groupModel.addGroup(userid,group.getId(),"creator");
    }
}

//加入群组业务
void ChatService::addGroup(const TcpConnectionPtr &cnn, json &js, Timestamp time)
{
    /*考虑 客户端传到服务端的消息结构
    js["msgid"]=ADD_GROUP_MSG;
    js["id"]=userid;  //申请加入群组的用户id  userid
    js["groupid"]=groupid;  //用户所要加入的群组id
    除了创建群组的用户，将其他加入群组的人的grouprole属性 都设置为 normal
    */
    int userid = js["id"];
    int groupid = js["groupid"];
    _groupModel.addGroup(userid, groupid, "normal");
}

//群组聊天业务
void ChatService::groupChat(const TcpConnectionPtr &cnn, json &js, Timestamp time)
{
    /*客户端传给服务端的消息格式
    GROUP_CHAT_MSG    // 群组聊天业务 9
    js["msgid"]=GROUP_CHAT_MSG;
    js["id"]=userid;
    js["groupid"]=groupid;
    群组聊天就是将该用户userid的消息发送给群组中其他的用户
    群组中其他的用户如果在线就直接发送消息  如果不在线，就保存到offlinemessage表中
    */
    //首先通过userid和groupid找到 群组groupid中除了用户userid的其他所有用户
    int userid = js["id"];
    int groupid = js["groupid"];
    std::vector<int> groupUserVec;
    groupUserVec = _groupModel.queryGroupUser(userid, groupid);

    //涉及到_userCnnMap的操作 要注意线程安全
    std::unique_lock<std::mutex> lck(_userCnnMtx);

    //找到群组中其他的所有用户之后，遍历groupUserVec，然后通过_userCnnMap判断用户是否在线，在线直接发送消息，不在线则保存到offlinemessage表中
    for (auto userid : groupUserVec)
    {
        auto it = _userCnnMap.find(userid);
        if ( it != _userCnnMap.end())  //说明用户userid在线
        {
            //直接发送消息
            it->second->send(js.dump());
        }
        else //用户userid不在线
        {
            //将消息存入offlinemessage表中
            _offlinemsg.insert(userid, js.dump());
        }
    }
}

/*
cnn是TcpConnectionPtr类型
TcpConnectionPtr 是 Muduo 网络库 中定义的一个智能指针类型，指向 TcpConnection 对象，通常用于表示一条活跃的 TCP 连接。

typedef std::shared_ptr<TcpConnection> TcpConnectionPtr;
它的生命周期由 Muduo 网络库自动管理。

常见成员函数（通过 TcpConnectionPtr 调用）
cnn->send(data)：发送数据到客户端
cnn->shutdown()：关闭连接（半关闭）
cnn->connected()：是否仍保持连接
cnn->peerAddress()：对端地址
cnn->localAddress()：本地地址
cnn->setContext() / conn->getContext()：绑定上下文（可保存登录信息、用户ID等）
*/