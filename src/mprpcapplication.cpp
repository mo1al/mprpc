#include"mprpcapplication.h"
#include<iostream>
#include"unistd.h"
#include<string>
Config MprpcApplication::m_config;
void ShowArgHelp()
{
    std::cout<<"format: command -i <configfile>"<<std::endl;
}
void MprpcApplication::Init(int argc,char**argv)
{
    if(argc<2)
    {
        ShowArgHelp();
        exit(EXIT_FAILURE);
    }
    int c = 0;
    std::string config_file;
    while((c=getopt(argc,argv,"i:"))!=-1)
    {
        switch (c)
        {
        case 'i':
            config_file = optarg;
            break;
        case '?':
            //未定义的选项
            // std::cout<<"Invaild Args!"<<std::endl;
            ShowArgHelp();
            exit(EXIT_FAILURE);
        case ':':
            //缺少参数
            // std::cout<<"Need Args"<<std::endl;
            ShowArgHelp();
            exit(EXIT_FAILURE);
        default:
            break;
        }
    }
    m_config.LoadConfigFile(config_file.c_str());
}

MprpcApplication& MprpcApplication::GetInstance()
{
    static MprpcApplication instance;
    return instance;
}
Config& MprpcApplication::GetConfig()
{
    return m_config;
}