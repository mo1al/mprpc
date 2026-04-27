#include"logger.h"
#include<time.h>
#include<iostream>
Logger::Logger()
{
    //启动写日志线程
    std::thread writeThread([&](){
        for(;;)
        {
            time_t now = time(nullptr);
            tm* nowtm  =localtime(&now);
            //buf是格式
            char buf[124] = {0};
            sprintf(buf,"%d-%d-%d.txt",nowtm->tm_year+1900,nowtm->tm_mon+1,nowtm->tm_mday);
            FILE* pf = fopen(buf,"a+");
            if(pf==nullptr)
            {
                std::cout<<"文件打开失败!!! 文件名："<<buf<<std::endl;
                return ;
            }    
            //写进文件里面
            std::string msg = lq.Pop();
            char time_buf[128] = {0};
            sprintf(time_buf,"%d-%d-%d ->[%s] ",nowtm->tm_hour,nowtm->tm_min,nowtm->tm_sec,(level==INFO?"INFO":"ERROR"));
            //前插入
            msg.insert(0,time_buf);
            fputs(msg.c_str(),pf);
            fclose(pf);//写完就关了
        }
    }); 
    writeThread.detach();
}
Logger& Logger::GetInstance()
{
    static Logger instance;
    return instance;
}
void Logger::SetLogLevel(int level_)
{
    level = level_;
}
void Logger::Log(std::string msg)
{
    lq.Push(msg);
}