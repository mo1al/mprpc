#include<iostream>
#include<friend.pb.h>
#include"mprpcapplication.h"

int main(int argc,char**argv)
{
    
    MprpcApplication::Init(argc,argv);
    //通过channel->callmethod去序列化和网络发送
    fixbug::FriendServiceRpc_Stub stub(new MprpcChannel());
    fixbug::GetFriendListRequest request;
    //rpc方法的请求参数
    request.set_id(1);
    //rpc的响应
    fixbug::GetFriendListResponse response;
    //发起rpc方法的调用
    MprpcController controller;
    stub.GetFriendList(&controller,&request,&response,nullptr);
    //通过controller控制状态信息
    if(controller.Failed())
    {
        std::cout<<controller.ErrorText()<<std::endl;
        return 0;
    }
    //读取响应
    if(response.result().errcode()==0)
    {   
        std::cout<<"response success : ";
        for(int i=0;i<response.friends_size();i++)
        {
            std::cout<<response.friends(i)<<std::endl;
        }
    }
    else
    {
        std::cout<<"response failure : "<<response.result().errmsg()<<std::endl;
    }
    return 0;
}