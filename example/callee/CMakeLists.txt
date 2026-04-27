set(SRC_LIST  friendServer.cpp ../friend.pb.cc) #目前只编译friendserver的文件没有编译userserver的文件
add_executable(provider ${SRC_LIST})
target_link_libraries(provider mprpc protobuf)