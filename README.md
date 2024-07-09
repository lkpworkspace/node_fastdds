# node_fastdds
myframe's node module

## 快速本地构建
```sh
# 下载/构建/安装依赖库
cd 3rd
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=../output
cmake --build build -j --config Release
# 构建安装
cd ..
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=./output -DCMAKE_PREFIX_PATH=./output
cmake --build build -j --config Release --target install
```

## 消息格式
```c++
auto mailbox = GetMailbox();
auto send_msg = std::make_shared<myframe::Msg>();
send_msg->SetData("hello,world");
mailbox->Send("actor.xxx.yyy", std::move(send_msg));
```
