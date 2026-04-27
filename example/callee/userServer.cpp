#include<iostream>
#include<string>
#include"user.pb.h"
#include"mprpcapplication.h"
#include"rpcprovider.h"

class UserService : public fixbug::UserServiceRpc
{
public:
    bool Login(std::string name,std::string pwd)
    {
        std::cout<<"doing local service : Login"<<std::endl;
        return true;
    }
    bool Register(uint32_t id,std::string name,std::string pwd)
    {   
        std::cout<<"doing local service : Register"<<std::endl;
        return true;
    }
    /*
        1.caller发送Login(request) ->muduo ->callee
        2.callee就去获取数据做本地化业务
    */
    void Login(::google::protobuf::RpcController * controller,
                    const ::fixbug::LoginRequest* request,
                    ::fixbug::LoginResponse* response,
                    ::google::protobuf::Closure* done)
    {

        //1.获取参数
        std::string name = request->name();
        std::string pwd = request->pwd();
        //2.本地业务
        bool login_result = Login(name,pwd);
        //3.把响应写入 
        fixbug::ResultCode*code = response->mutable_result();
        code->set_errcode(0);
        code->set_errmsg("");
        response->set_success(login_result);
        //4.执行回调操作 执行响应对象的序列化和网络发送
        done->Run();
    }
    
    void Register(::google::protobuf::RpcController* controller,
                       const ::fixbug::RegisterRequest* request,
                       ::fixbug::RegisterReponse* response,
                       ::google::protobuf::Closure* done)
    {
        uint32_t id = request->id();
        std::string name = request->name();
        std::string pwd = request->pwd();

        bool register_result = Register(id,name,pwd);

        fixbug::ResultCode* code = response->mutable_result();
        code->set_errcode(0);
        code->set_errmsg("");
        response->set_success(register_result);

        done->Run();
    }
    
};
int main(int argc,char**argv) 
{
    //完成初始化框架操作
    MprpcApplication::Init(argc,argv);
    //provider是一个rpc网络服务对象 把userService发布到rpc节点上
    RpcProvider provider;
    provider.NotifyService(new UserService());

    // 启动一个rpc服务发布节点 run以后线程阻塞 等待远程调用
    provider.Run();
    return 0;
}