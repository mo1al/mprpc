#include"rpcprovider.h"
#include"rpcheader.pb.h"
#include"logger.h"
//框架提供给外部使用的 可以发布rpc方法的函数接口
void RpcProvider::NotifyService(google::protobuf::Service* service)
{
    ServiceInfo service_info;
    //获取服务对象的描述信息
    const google::protobuf::ServiceDescriptor* pserviceDesc = service->GetDescriptor();
    //获取服务的名字
    std::string service_name = pserviceDesc->name();
    LOG_INFO("service_name : %s\n",service_name.c_str());
    int methodCnt = pserviceDesc->method_count();
    for(int i=0;i<methodCnt;i++)
    {
        const google::protobuf::MethodDescriptor* pmethodDesc = pserviceDesc->method(i);
        std::string method_name = pmethodDesc->name();
        service_info.m_methodMap[method_name] =  pmethodDesc;
        LOG_INFO("service_method : %s\n",method_name.c_str());
    }
    service_info.m_service = service;
    //服务对象的名字 和 结构体(包含service本身和包装为map的方法和名字)
    m_serviceInfoMap[service_name] = service_info;
}
//启动rpc服务节点，开始提供远程rpc调用服务
void RpcProvider::Run()
{
    std::string ip = MprpcApplication::GetInstance().GetConfig().Load("rpcserverip");
    int16_t port = atoi(MprpcApplication::GetInstance().GetConfig().Load("rpcserverport").c_str());

    muduo::net::InetAddress address(ip,port);
    //创建tcpserver对象
    muduo::net::TcpServer server(&m_eventLoop,address,"RpcProvier");
    //绑定连接回调和消息回调  muduo库去调用函数
    server.setConnectionCallback(std::bind(&RpcProvider::OnConnection,this,std::placeholders::_1));
    server.setMessageCallback(std::bind(&RpcProvider::OnMessage,
        this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3));
    //设置muduo库的线程数量
    server.setThreadNum(4);
    //向zk注册服务
    ZkClient zkCli ; 
    zkCli.Start();
    for(auto&sp:m_serviceInfoMap)
    {
        // /service_name
        std::string service_path = "/"+sp.first;
        zkCli.Create(service_path.c_str(),nullptr,0);
        for(auto&mp:sp.second.m_methodMap)
        {
            // /service_name/method_name 
            std::string method_path = service_path+"/"+mp.first;
            char method_path_data[128] = {0};
            sprintf(method_path_data,"%s:%d",ip.c_str(),port);//存储ip port   
            zkCli.Create(method_path.c_str(),method_path_data,strlen(method_path_data),ZOO_EPHEMERAL); //创建临时性节点 挂掉就关闭zkServer
        }
    }
    std::cout<<"RpcProvider start service "<<"ip:"<<ip<<" port:"<<port<<std::endl;
    //启动网络服务
    server.start();
    m_eventLoop.loop();
}
//新的socket连接回调
void RpcProvider::OnConnection(const muduo::net::TcpConnectionPtr&conn)
{
    //客户端关闭了连接的情况
    if(!conn->connected())
    {
        //关闭文件描述符
        conn->shutdown();
    }
}
void RpcProvider::OnMessage(const muduo::net::TcpConnectionPtr&conn,
    muduo::net::Buffer*buffer,muduo::Timestamp tmp)
{
    std::string recv_buf = buffer->retrieveAllAsString();
    uint32_t headsize = 0;
    recv_buf.copy((char*)&headsize,4,0);

    std::string rpc_header_str = recv_buf.substr(4,headsize);//密文
    mprpc::RpcHeader rpcHeader; //明文

    std::string service_name;
    std::string method_name;
    uint32_t args_size;

    if(rpcHeader.ParseFromString(rpc_header_str))
    {
        //反序列化成功
        service_name = rpcHeader.service_name();
        method_name = rpcHeader.method_name();
        args_size = rpcHeader.args_size();
    }
    else{
        //反序列化失败
        LOG_ERROR("反序列化失败;rpc_header_str : %s ",rpc_header_str.c_str())
    }
    std::string args_str = recv_buf.substr(4+headsize,args_size);

    //打印调试信息
    std::cout << "=====================================" << std::endl;
    std::cout << "header_size: " << headsize << std::endl;
    std::cout << "rpc_header_str: " << rpc_header_str << std::endl;
    std::cout << "service_name: " << service_name << std::endl;
    std::cout << "method_name: " << method_name << std::endl;
    std::cout << "args_str : " << args_str << std::endl;
    std::cout << "=====================================" << std::endl;

    //根据参数 接下来就是给你完成业务了 
    auto it = m_serviceInfoMap.find(service_name);//service结构体
    if(it==m_serviceInfoMap.end())
    {
        std::cout << "service name : "<< service_name <<" not exist "<<std::endl; 
        return ;
    }
    auto mit = it->second.m_methodMap.find(method_name);//map存的是方法
    if(mit==it->second.m_methodMap.end())
    {
        std::cout << "mrthod name : "<< method_name <<" not exist "<<std::endl;
        return ;
    }
    google::protobuf::Service* service = it->second.m_service;//获取服务对象
    const google::protobuf::MethodDescriptor* method = mit->second;//获取相对应的方法
    //生成业务需要的request和reponse
    google::protobuf::Message* request = service->GetRequestPrototype(method).New();
    if(!request->ParseFromString(args_str))
    {
        std::cout<<"request parse error!,content"<<args_str<<std::endl;
        return ; 
    }
    google::protobuf::Message* reponse = service->GetResponsePrototype(method).New();
    //给下面的method方法的调用 绑定一个closure的回调函数
    google::protobuf::Closure* done= google::protobuf::NewCallback
        <RpcProvider,const muduo::net::TcpConnectionPtr&,google::protobuf::Message*>
        (this,&RpcProvider::sendRpcResponse,conn,reponse);
    //框架上自动完成我们需要做的业务(依据远端rpc请求完成)
    service->CallMethod(method,nullptr,request,reponse,done);
}
//Closure的回调函数执行逻辑  用于序列化加muduo库进行网络发送
void RpcProvider::sendRpcResponse(const muduo::net::TcpConnectionPtr&conn,google::protobuf::Message*response)
{
    std::string reponse_str;
    if(response->SerializePartialToString(&reponse_str))
    {
        //序列化成功后就开始发送
        conn->send(reponse_str);
    }
    else
    {
        std::cout<<"provider : 序列化失败 "<<std::endl;
    }
    conn->shutdown();//直接关闭给更多的调用方去调用
}