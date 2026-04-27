#pragma once
#include<unordered_map>
#include<string>
class Config
{
public:
    void LoadConfigFile(const char*config_file);
    std::string Load(const std::string &key);
    void Trim(std::string&srcbuf);
private:
    std::unordered_map<std::string,std::string>m_configMap;
};