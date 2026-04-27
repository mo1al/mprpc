#把当前目录下的所有源文件全部加载到src_list里面 容易不加载出来
aux_source_directory(. SRC_LIST)
#生成静态库
add_library(mprpc ${SRC_LIST})   
#链接muduo
target_link_libraries(mprpc muduo_net muduo_base pthread zookeeper_mt)
