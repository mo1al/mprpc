#pragma once    
#include"config.h"
#include"mprpcchannel.h"
#include"mprpccontroller.h"
//mrpc框架基础类 负责框架初始化操作
class MprpcApplication
{
public:
    static void Init(int argc,char**argv);
    static MprpcApplication& GetInstance();
    static Config& GetConfig();
private:
    static Config m_config;
    MprpcApplication(){}
    MprpcApplication(const MprpcApplication&)=delete;
    MprpcApplication& operator=(const MprpcApplication&)=delete;
};