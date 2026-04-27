#pragma once
#include"google/protobuf/service.h"
#include"muduo/net/TcpServer.h"
#include"muduo/net/InetAddress.h"
#include"muduo/net/EventLoop.h"
#include"muduo/net/TcpConnection.h"
#include"mprpcapplication.h"  
#include<functional>
#include<iostream>
#include<string>
#include<google/protobuf/descriptor.h>
#include<unordered_map>
#include"zookeeperutil.h"
//框架提供给发布到网络上的服务对象类
class RpcProvider
{
public:
    //框架提供给外部使用的 可以发布rpc方法的函数接口
    void NotifyService(google::protobuf::Service* service);
    //启动rpc服务节点，开始提供远程rpc调用服务
    void Run();
private:
    // std::unique_ptr<muduo::net::TcpServer> m_tcpserverPtr;
    muduo::net::EventLoop m_eventLoop;
    // 服务类型信息
    struct ServiceInfo
    {
        google::protobuf::Service* m_service; // 保存服务对象
        std::unordered_map<std::string,const google::protobuf::MethodDescriptor*>m_methodMap; // 保存服务的方法
    };
    std::unordered_map<std::string,ServiceInfo>m_serviceInfoMap;
    //设计连接回调
    void OnConnection(const muduo::net::TcpConnectionPtr&conn);
    //设置实际读写回调
    void OnMessage(const muduo::net::TcpConnectionPtr&,muduo::net::Buffer*,muduo::Timestamp);
    //closure的回调操作 用于序列化rpc的响应和发送 
    void sendRpcResponse(const muduo::net::TcpConnectionPtr&,google::protobuf::Message*);
};