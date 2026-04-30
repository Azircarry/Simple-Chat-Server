#ifndef CHATSERVICE_H
#define CHATSERVICE_H
#include <unordered_map>
#include <functional>
#include <muduo/net/TcpConnection.h>
using namespace muduo;
using namespace muduo::net;
#include <json.hpp>
using json = nlohmann::json;
#include "usermodel.hpp"
#include "user.hpp"
#include <mutex>
#include "offlinemessage.hpp"
#include "friendmodel.hpp"
#include "group.hpp"
#include "groupuser.hpp"
#include "groupmodel.hpp"

//表示处理消息的事件回调方法类型
using msgHandler = std::function<void(const TcpConnectionPtr&, json&, Timestamp)>;

//聊天服务器业务类   单例模式
class ChatService
{
public:
    //定义一个接口 用来返回该类的唯一实例对象   线程安全的懒汉式单例实现
    static ChatService* getInstance();

    //登录业务
    void login(const TcpConnectionPtr& cnn, json& js, Timestamp time);

    //注册业务
    bool reg(const TcpConnectionPtr &cnn, json &js, Timestamp time);

    //获取消息id对应的业务处理函数
    msgHandler getHandler(int msgid);

    //客户端异常断开
    void clientCloseException(const TcpConnectionPtr &cnn);

    //一对一聊天业务
    void oneChat(const TcpConnectionPtr &cnn, json &js, Timestamp time);

    //服务端断开 ctrl+c
    void reset();

    //添加好友业务
    void addFriend(const TcpConnectionPtr &cnn, json &js, Timestamp time);

    //群组业务
    //创建群组  加入群组  群组聊天
    //创建群组业务
    void creatGroup(const TcpConnectionPtr &cnn, json &js, Timestamp time);
    //加入群组业务
    void addGroup(const TcpConnectionPtr &cnn, json &js, Timestamp time);
    //群组聊天业务
    void groupChat(const TcpConnectionPtr &cnn, json &js, Timestamp time);

private:
    //单例模式实现的话要让构造函数私有化
    ChatService();

    //每一个msgid对应一个业务  每一个业务实现自己的功能  登录  注册  注销等
    //所以需要一个msgid与业务的映射关系  使用map容器存储msgid和业务函数
    //存储消息id和其对应的业务处理方法
    std::unordered_map<int, msgHandler> _msgHandlerMap;   

    //user数据表操作类对象
    UserModel _usermodel;

    //后续要实现用户与用户之间的消息往来  所以需要实现 记录 用户的 上线连接 和 下线的连接断开
    std::unordered_map<int, TcpConnectionPtr> _userCnnMap;

    //保证_userCnnMap线程安全的互斥锁
    std::mutex _userCnnMtx;

    //离线数据操作类对象
    offlineMseeage _offlinemsg;

    //好友添加操作类对象
    friendModel _friendMode;

    //群组操作类对象
    groupModel _groupModel;
};

#endif