#include"config.h"
#include"string"
#include<iostream>
void Config::LoadConfigFile(const char*config_file)
{
    FILE* pf = fopen(config_file,"r");
    if(pf==nullptr)
    {
        std::cout<<"Invalid file"<<std::endl;
        exit(EXIT_FAILURE);
    }
    while(!feof(pf))
    {
        char buf[512] = {0};
        fgets(buf,sizeof(buf),pf);
        std::string srcbuf(buf);
        Trim(srcbuf);
        if(srcbuf[0]=='#'||srcbuf.empty())
        {
            continue;
        }
        std::string key;
        std::string value;
        int idx = srcbuf.find("="); 
        if(idx==-1){
            std::cout<<"No = Invaild file"<<std::endl;
            continue;
        }
        key = srcbuf.substr(0,idx);
        Trim(key);
        //去掉\n
        int endidx = srcbuf.find("\n",idx);
        value = srcbuf.substr(idx+1,endidx-idx-1);
        //去掉空格
        Trim(value);
        m_configMap[key] = value;
    }
}
std::string Config::Load(const std::string &key)
{
    auto it = m_configMap.find(key);
    if(it != m_configMap.end())
    {
        return m_configMap[key];
    }
    return "";
}
void Config::Trim(std::string&srcbuf)
{
    //去掉字符串前面的空格
    int idx = srcbuf.find_first_not_of(" ");
    if(idx!=-1)
    {
        //有空格的话
        srcbuf = srcbuf.substr(idx,srcbuf.size()-idx);
    }
    //去掉后面的空格
    idx = srcbuf.find_last_not_of(" ");
    if(idx!=-1)
    {
        //找到了意味着后面有空格
        srcbuf=srcbuf.substr(0,idx+1);
    }

}