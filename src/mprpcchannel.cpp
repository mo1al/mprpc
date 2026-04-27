#include"mprpcchannel.h"
#include<string>
#include"rpcheader.pb.h"
#include"mprpcapplication.h"
#include <sys/types.h>          
#include <sys/socket.h>
#include <netinet/in.h>
#include<errno.h>
#include<arpa/inet.h>
#include<unistd.h>
/*
    header_size + service_name + method_name + args_size args_str 防止粘包的问题(前加大小)
    rpc请求的格式
*/
//所有通过stub代理对象调用的rpc方法 都走到这里 进行数据序列化和网络发送
void MprpcChannel::CallMethod(const google::protobuf::MethodDescriptor* method,
                        google::protobuf::RpcController* controller, const google::protobuf::Message* request,
                        google::protobuf::Message* response, google::protobuf::Closure* done)
{
    const google::protobuf::ServiceDescriptor* sd = method->service();
    std::string service_name = sd->name();
    std::string method_name = method->name();
    uint32_t args_size = 0;
    std::string args_str;
    //序列化
    if(request->SerializeToString(&args_str))  
    {
        args_size = args_str.size();
    }
    else
    {
        controller->SetFailed(" serialize request error ! ");
        return ; 
    }
    //发送rpc Header
    mprpc::RpcHeader rpcHeader;
    rpcHeader.set_service_name(service_name);
    rpcHeader.set_method_name(method_name);
    rpcHeader.set_args_size(args_size);

    uint32_t rpc_header_size = 0;
    std::string rpc_header_str;
    // 再次序列化
    if(rpcHeader.SerializeToString(&rpc_header_str))
    {   
        rpc_header_size = rpc_header_str.size();
    }
    else
    {
        controller->SetFailed("serialize rpcHeader error!");
        return ; 
    } 

    //组织发送的rpc请求的字符串
    std::string send_rpc_str ;

    send_rpc_str.append((char*)&rpc_header_size,4);//二进制的header_size
    send_rpc_str += rpc_header_str;//header+arg_size
    send_rpc_str += args_str;//arg_str

    //打印调试信息
    std::cout << "=====================================" << std::endl;
    std::cout << "header_size: " <<rpc_header_size<< std::endl;
    std::cout << "rpc_header_str: " << rpc_header_str << std::endl;
    std::cout << "service_name: " << service_name << std::endl;
    std::cout << "method_name: " << method_name << std::endl;
    std::cout << "args_str : " << args_str << std::endl;
    std::cout << "=====================================" << std::endl;

    //客户端去找服务器端要连接
    int cfd = socket(AF_INET,SOCK_STREAM,0);
    if(cfd==-1)
    {
        char errText[512] = {0};
        sprintf(errText,"create socket error;errno : %d",errno);
        controller->SetFailed(errText);
        return ; 
    }

    // std::string ip = MprpcApplication::GetInstance().GetConfig().Load("rpcserverip");
    // int16_t port = atoi(MprpcApplication::GetInstance().GetConfig().Load("rpcserverport").c_str());
    //现在去zk里面拿配置信息
    ZkClient zkCli;
    zkCli.Start();
    std::string method_path = "/"+service_name+"/"+method_name;
    std::string host_data = zkCli.GetData(method_path.c_str());
    if(host_data=="")
    {
        controller->SetFailed(method_path+"is not exist");
        return ;
    }
    int idx = host_data.find(":");
    if(idx==-1)
    {
        controller->SetFailed(method_path+"address is invalid");
    }
    std::string ip = host_data.substr(0,idx);
    uint16_t port = atoi(host_data.substr(idx+1,host_data.size()-idx).c_str());//字符串转int

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip.c_str());
    if(connect(cfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        char errText[512] = {0};
        sprintf(errText,"connected failure; errno : %d",errno);
        controller->SetFailed(errText);
        close(cfd);
        return ;
    }
    //sizeof(send_rpc_str) 返回的是字符串本身的长度 而不是内容本身的长度
    if(send(cfd,send_rpc_str.c_str(),send_rpc_str.size(),0)==-1)
    {
        char errText[512] = {0};
        sprintf(errText,"send error ; errno : %d",errno);
        controller->SetFailed(errText);
        close(cfd);
        return ; //返回这次的rpc调用 也就是本次的失败但不断开程序
    }
    char recv_buf[1024] = {0};
    int recv_size = 0;
    if((recv_size=recv(cfd,recv_buf,1024,0))==-1)
    {
        char errText[512] = {0};
        sprintf(errText,"recv error ! errno ; errno : %d",errno);
        controller->SetFailed(errText);
        close(cfd);
        return ;
    }

    if(!response->ParseFromArray(recv_buf,recv_size))
    {
        char errText[512] = {0};
        sprintf(errText,"parse response error recv_str : %s",recv_buf);
        controller->SetFailed(errText);
        close(cfd);
        return ; 
    }
    close(cfd); 
    //每次都要close麻烦 可以智能指针自动管理去关闭连接 待优化
}   