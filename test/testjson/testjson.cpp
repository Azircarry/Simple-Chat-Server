#include "json.hpp"
using json = nlohmann::json;

#include <iostream>
#include <vector>
#include <map>
#include <string>

//数据结构序列化
//json序列化示例一
void func1()
{
    json js;
    js["msg_type"] = 2;
    js["from"] = "zhang san";
    js["to"] = "li si";
    js["msg"] = "hello,what are you doing now";
    js["sa"]["as"]["a"] = "sasasas";
    std::string sendBuf = js.dump();   //dump就是输出的意思
    //std::cout << sendBuf.c_str() << std::endl;
    //std::cout << "before output" << std::endl;
    std::cout << sendBuf << std::endl;
    std::cout << js["sa"] << std::endl;
    //std::cout << js << std::endl;
}

//json序列化示例二   
void func2()
{
    json js;
    //添加数组
    js["id"] = {1, 2, 3, 4, 5};
    //添加key-value
    js["name"] = "zhang san";

    //添加对象
    js["msg"]["zhang san"] = "hello world";
    js["msg"]["liu shuo"] = "hello china";
    //上面两句等同于下面这一句  一次性添加数组对象
    js["msg"] = {{"zhang san", "hello world"}, {"liu shuo", "hello china"}};

    std::cout << js << std::endl;
    std::cout << js["id"][0] << std::endl;
    std::cout << js["msg"] << std::endl;
    std::cout << js["msg"]["zhang san"] << std::endl;
}

//json序列化示例
//容器序列化
void func3()
{
    json js;
    std::vector<int> vec;
    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(5);
    js["list"] = vec;

    std::map<int, std::string> mp;
    mp.insert({1, "黄山"});
    mp.insert({2, "华山"});
    mp.insert({3, "泰山"});
    js["path"] = mp;

    std::string sendBuf = js.dump();   //dump即 json数据对象  =》序列化 json字符串
    std::cout << sendBuf << std::endl;
    std::cout << js["path"][1] << std::endl;
}

//json数据反序列化    接收到json字符串  =》 json数据对象
std::string func4()
{
    json js;
    js["msg_type"] = 2;
    js["from"] = "zhang san";
    js["to"] = "li si";
    js["msg"] = "hello,what are you doing now";

    std::string sendBuf = js.dump();   
    return sendBuf;
}

std::string func5()
{
    json js;
    //添加数组
    js["id"] = {1, 2, 3, 4, 5};
    //添加key-value
    js["name"] = "zhang san";

    //添加对象
    js["msg"]["zhang san"] = "hello world";
    js["msg"]["liu shuo"] = "hello china";
    //上面两句等同于下面这一句  一次性添加数组对象
    js["msg"] = {{"zhang san", "hello world"}, {"liu shuo", "hello china"}};

    std::string sendBuf = js.dump();
    return sendBuf;
}

std::string func6()
{
    json js;
    std::vector<int> vec;
    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(5);
    js["list"] = vec;

    std::map<int, std::string> mp;
    mp.insert({1, "黄山"});
    mp.insert({2, "华山"});
    mp.insert({3, "泰山"});
    js["path"] = mp;

    std::string sendBuf = js.dump();   //dump即 json数据对象  =》序列化 json字符串
    return sendBuf;
}

int main()
{
    std::cout << "---- func1 ----" << std::endl;
    func1();
    std::cout << "---------------" << std::endl;

    std::cout << "---- func2 ----" << std::endl;
    func2();
    std::cout << "---------------" << std::endl;

    std::cout << "---- func3 ----" << std::endl;
    func3();
    std::cout << "---------------" << std::endl;

    std::cout << "---- func4 ----" << std::endl;
    std::string recvBuf4 = func4();
    std::cout << recvBuf4 << std::endl;
    json jsbuf4 = json::parse(recvBuf4);   //parse  将json字符串  =》 json数据对象
    std::cout << jsbuf4["msg"] << std::endl;
    std::cout << "---------------" << std::endl;

    std::cout << "---- func5 ----" << std::endl;
    std::string recvBuf5 = func5();
    json jsbuf5 = json::parse(recvBuf5);   //parse  将json字符串  =》 json数据对象
    std::cout << jsbuf5["msg"] << std::endl;
    std::cout << "---------------" << std::endl;

    std::cout << "---- func6 ----" << std::endl;
    std::string recvBuf6 = func6();
    json jsbuf6 = json::parse(recvBuf6);   //parse  将json字符串  =》 json数据对象
    std::cout << jsbuf6["list"] << std::endl;
    std::cout << jsbuf6["path"] << std::endl;
    std::vector<int> vec = jsbuf6["list"];

    auto arr = jsbuf6["list"];  
    std::cout << arr[0] << std::endl;

    auto arr1 = jsbuf6["path"];  
    std::cout << arr1[0][1] << std::endl;

    for (auto &e : vec)    
    {
        std::cout << e << " ";
    }
    std::cout << std::endl;

    std::map<int, std::string> mp = jsbuf6["path"];
    for (auto &e : mp)     
    {
        std::cout << e.first << " " << e.second << std::endl;
    }   


    return 0;
}