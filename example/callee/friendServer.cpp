#include<iostream>
#include<string>
#include"friend.pb.h"
#include"mprpcapplication.h"
#include"rpcprovider.h"
#include<vector>
#include"logger.h"
class FriendService : public fixbug::FriendServiceRpc
{
public:
    //做业务
    std::vector<std::string> GetFriendLists(uint32_t id)
    {
        std::cout<<"do GetFriendsLists service!"<<id<<std::endl;
        res.push_back("x");
        return res;
    }
    void GetFriendList(::google::protobuf::RpcController* controller,
                       const ::fixbug::GetFriendListRequest* request,
                       ::fixbug::GetFriendListResponse* response,
                       ::google::protobuf::Closure* done)
    {
        uint32_t id = request->id();

        std::vector<std::string>friendList = GetFriendLists(id);

        response->mutable_result()->set_errcode(0);
        response->mutable_result()->set_errmsg("");
        for(auto& name : friendList)
        {
            std::string* p = response->add_friends();
            *p = name;
        }

        done->Run();
    }
private:
    std::vector<std::string>res;
};

int main(int argc,char**argv) 
{
    LOG_INFO("first logger info \n");
    LOG_INFO("%s:%s:%d \n",__FILE__,__FUNCTION__,__LINE__);

    //完成初始化框架操作
    MprpcApplication::Init(argc,argv);
    
    //provider是一个rpc网络服务对象 把userService发布到rpc节点上
    RpcProvider provider;
    provider.NotifyService(new FriendService());

    // 启动一个rpc服务发布节点 run以后线程阻塞 等待远程调用
    provider.Run();
    return 0;
}