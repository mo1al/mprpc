#pragma once
#include<queue>
#include<thread>
#include<mutex>
#include<condition_variable>
template<typename T>
class LockQueue
{
public:
    LockQueue(int capacity_=124):capacity(capacity_){}
    void Push(const T&data)
    {
        std::lock_guard<std::mutex>lock(mtx);
        if(size<capacity)
        {
            q.push(data);
            size++;
            cond.notify_one();
        }
    }
    T Pop()
    {
        std::unique_lock<std::mutex>lock(mtx);
        while(q.empty())
        {            
            cond.wait(lock);//等待时把锁释放了
        }
        auto str = q.front();
        q.pop();
        size--;
        return str;
    }

private:
    std::mutex mtx;
    std::condition_variable cond;
    std::queue<T>q;
    int size ;
    int capacity ;
};