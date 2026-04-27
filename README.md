# Mprpc

轻量级 C++ RPC 框架，基于 protobuf 和 muduo 网络库实现，支持 ZooKeeper 服务注册与发现。

## 技术栈

- **C++11** - 主要开发语言
- **Protobuf** - RPC 序列化和接口定义
- **Muduo** - 高性能 TCP 网络库
- **ZooKeeper** - 服务注册与发现
- **CMake** - 构建系统

## 项目结构

```
mprpc/
├── src/                        # 框架核心源码
│   ├── include/               # 头文件
│   │   ├── config.h           # 配置管理
│   │   ├── logger.h           # 日志系统
│   │   ├── lockqueue.h        # 线程安全队列
│   │   ├── mprpcapplication.h # 框架初始化
│   │   ├── mprpcchannel.h     # RPC 通道(客户端)
│   │   ├── mprpccontroller.h   # RPC 控制期
│   │   ├── rpcprovider.h      # RPC 服务提供者
│   │   └── zookeeperutil.h    # ZooKeeper 工具类
│   └── *.cpp                  # 实现文件
├── example/                    # 示例代码
│   ├── *.proto                # Protobuf 接口定义
│   ├── callee/                # RPC 服务端示例
│   └── caller/                # RPC 客户端示例
├── bin/                        # 编译输出目录(可执行文件)
├── lib/                        # 编译输出目录(静态库)
└── CMakeLists.txt             # 顶层构建配置
```

## 核心组件

### 1. RpcProvider

RPC 服务端，提供远程方法发布能力。

### 2. MprpcChannel

RPC 客户端通道，负责序列化请求并网络发送。

### 3. ZkClient

ZooKeeper 客户端，用于服务注册与发现。

### 4. Logger

日志系统，支持 INFO 和 ERROR 级别。

### 5. Config

配置管理，读取 `test.conf` 配置文件。

## 快速开始

### 环境依赖

- CMake >= 3.0
- Protobuf
- Muduo
- ZooKeeper

### 编译项目

```bash
mkdir build && cd build
cmake ..
make
```

编译完成后：

- 可执行文件位于 `bin/` 目录
- 静态库位于 `lib/` 目录

### 运行示例

1. 启动 ZooKeeper 服务
2. 修改 `bin/test.conf` 配置文件
3. 启动服务提供端

```bash
cd bin
./provider
```

1. 启动客户端调用

```bash
cd bin
./consumer
```

## 示例接口

框架提供了两个示例 RPC 服务：

### UserService

- `Login` - 用户登录
- `Register` - 用户注册

### FriendService

- `GetFriendList` - 获取好友列表

## 配置文件格式

```conf
rpcserverip=127.0.0.1
rpcserverport=8080
zookeeperip=127.0.0.1
zookeeperport=2181
```

## 使用框架开发 RPC 服务

### 1. 定义 Proto 文件

```protobuf
syntax = "proto3";
package fixbug;

option cc_generic_services = true;

message Request {}
message Response {}

service YourServiceRpc {
  rpc YourMethod(Request) returns (Response);
}
```

### 2. 实现服务类

```cpp
class YourService : public fixbug::YourServiceRpc
{
public:
    void YourMethod(::google::protobuf::RpcController* controller,
                    const Request* request,
                    Response* response,
                    ::google::protobuf::Closure* done)
    {
        // 业务逻辑
        done->Run();
    }
};
```

### 3. 发布服务

```cpp
RpcProvider provider;
provider.NotifyService(new YourService());
provider.Run();
```

### 4. 客户端调用

```cpp
fixbug::YourServiceRpc_Stub stub(new MprpcChannel());
Request request;
Response response;
MprpcController controller;
stub.YourMethod(&controller, &request, &response, nullptr);
```

### 框架图
/mprpc/image.png
