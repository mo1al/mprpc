#pragma once
#include<semaphore.h>
#include<zookeeper/zookeeper.h>
#include<string>

class ZkClient
{
public:
    ZkClient();
    ~ZkClient();
    //在客户端启动zk服务器
    void Start();
    //在zkserver上根据path创建rpc节点服务
    void Create(const char*path,const char*data,int datalen,int state=0);//0是永久性节点
    //根据路劲获取相应的数据
    std::string GetData(const char*path);
private:
    zhandle_t* handle_;
};