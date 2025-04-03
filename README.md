# node_fastdds
myframe's node module

## 快速本地构建
```sh
# 下载/构建/安装依赖库
cmake -S 3rd -B build_3rd \
    -DDEPS_SOURCE_DIR:PATH=${HOME}/librepos/src \
    -DDEPS_DOWNLOAD_DIR:PATH=${HOME}/librepos/pkg \
    -DCMAKE_INSTALL_PREFIX=output
cmake --build build_3rd -j --config Release
# 构建安装
cmake -S . -B build_proj -DCMAKE_INSTALL_PREFIX=output -DCMAKE_PREFIX_PATH=output
cmake --build build_proj -j --config Release --target install
```

## 消息格式
```c++
auto mailbox = GetMailbox();
auto send_msg = std::make_shared<myframe::Msg>();
send_msg->SetData("hello,world");
mailbox->Send("actor.xxx.yyy", std::move(send_msg));
```
