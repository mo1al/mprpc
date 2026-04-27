#pragma once
#include"lockqueue.h"
#include"string"
#include<memory>
enum LogLevel
{
    INFO,
    ERROR,
};
class Logger
{
public:
    static Logger& GetInstance();
    void SetLogLevel(int level_);
    void Log(std::string msg);
private:
    LockQueue<std::string>lq;
    //单例模式实现
    Logger();
    Logger(const Logger&)=delete;
    Logger& operator=(const Logger&)=delete;
    int level;
};
#define LOG_INFO(format,...) \
do \
{   \
    Logger& log = Logger::GetInstance(); \
    log.SetLogLevel(INFO);  \
    char str[1024] = {0};   \
    snprintf(str,1024,format,##__VA_ARGS__); \
    log.Log(str);   \
}while(0);

#define LOG_ERROR(format,...) \
do \
{   \
    Logger& log = Logger::GetInstance(); \
    log.SetLogLevel(ERROR);  \
    char str[1024] = {0};   \
    snprintf(str,1024,format,##__VA_ARGS__); \
    log.Log(str);   \
}while(0);

