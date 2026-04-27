#include"zookeeperutil.h"
#include"mprpcapplication.h"
#include<semaphore.h>
#include<iostream>
#include<logger.h>
ZkClient::ZkClient():handle_(nullptr)
{

}

ZkClient::~ZkClient()
{
    if(handle_!=nullptr)
    {
        zookeeper_close(handle_);
    }
}
void global_watcher(zhandle_t *zh, int type, 
        int state, const char *path,void *watcherCtx)
{
    if(type==ZOO_SESSION_EVENT) //回调的消息类型是和会话相关的消息类型 
    {
        if(state==ZOO_CONNECTED_STATE) //客户端和服务端连接成功的话
        {
            sem_t* sem = (sem_t*)zoo_get_context(zh);
            sem_post(sem);
        }
    }
}

void ZkClient::Start()
{
    std::string ip = MprpcApplication::GetInstance().GetConfig().Load("zookeeperip");
    std::string port = MprpcApplication::GetInstance().GetConfig().Load("zookeeperport");
    std::string connstr = ip+":"+port;
    /*
        zookeeper_mt是多线程版本
        提供了3个线程:
        api调用线程
        网络io线程 pthread poll
        watcher 回调线程
    */
    handle_ = zookeeper_init(connstr.c_str(),global_watcher,30000,nullptr,nullptr,0);
    if(handle_==nullptr) //这只是句柄开辟成功 比如内存初始化而不是连接server成功
    {
        LOG_ERROR("zookeeper_init error\n");
        exit(EXIT_FAILURE);
    }
    sem_t sem ;
    sem_init(&sem,0,0);
    zoo_set_context(handle_,&sem); // 提供额外的信息
    sem_wait(&sem);//等待server+1信号量
    LOG_INFO("zookeeper_init success\n");
}
void ZkClient::Create(const char*path,const char*data,int datalen,int state)
{
    char buf[128] = {0};
    int buflen = sizeof(buf);
    int flag ;
    flag = zoo_exists(handle_,path,0,nullptr);//判断path路径的znode节点是否存在
    if(flag==ZNONODE)
    {
        //创建znode节点
        flag = zoo_create(handle_,path,data,datalen,
            &ZOO_OPEN_ACL_UNSAFE,state,buf,buflen);
        if(flag==ZOK)
        {
            LOG_INFO("Znode create success...path : %s\n",path);
        }
        else
        {
            LOG_ERROR("flag : %d ",flag);
            LOG_ERROR("znode create error ... path : %s\n",path);
            exit(EXIT_FAILURE);
        }
    }
}

std::string ZkClient::GetData(const char*path)
{
    char buf[64] ;
    int buflen = sizeof(buf);
    int flag = zoo_get(handle_,path,0,buf,&buflen,nullptr);
    if(flag!=ZOK)
    {
        LOG_ERROR("get znode error ... path : %s\n",path);
        return "";
    }
    else
    {
        return buf;
    }
}