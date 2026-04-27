#include<iostream>
#include<user.pb.h>
#include"mprpcapplication.h"
#include"mprpcchannel.h"
int main(int argc,char**argv)
{
    MprpcApplication::Init(argc,argv);
    //通过channel->callmethod去序列化和网络发送
    fixbug::UserServiceRpc_Stub stub(new MprpcChannel());
    fixbug::LoginRequest request;
    //rpc方法的请求参数
    request.set_name("zhang san");
    request.set_pwd("123456");
    //rpc的响应
    fixbug::LoginResponse response;
    //发起rpc方法的调用
    stub.Login(nullptr,&request,&response,nullptr);
    //读取响应
    if(response.result().errcode()==0)
    {   
        std::cout<<"response success:"<<response.success()<<std::endl;
    }
    else
    {
        std::cout<<"response failure : "<<response.result().errmsg()<<std::endl;
    }
    //第二次业务
    fixbug::RegisterRequest req;
    req.set_id(2000);
    req.set_name("mprpc");
    req.set_pwd("666666");
    fixbug::RegisterReponse rsp;
    stub.Register(nullptr,&req,&rsp,nullptr);
    if(rsp.result().errcode()==0)
    {
        std::cout<<"register success:"<<rsp.success()<<std::endl;
    }
    else
    {
        std::cout<<"register failure : "<<rsp.result().errmsg()<<std::endl;
    }
    return 0;
}