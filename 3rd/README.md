# node_fastdds deps

## 基于cmake构建依赖
进入代码库根目录执行以下命令：
```sh
cmake -S 3rd -B build_3rd -DCMAKE_INSTALL_PREFIX=output
cmake --build build_3rd -j --config Release
```

## 基于包管理构建依赖
进入代码库根目录执行以下命令：
```sh
mypm install --one-folder -p ${PWD}/output myframe,1.0.2
mypm install --one-folder -p ${PWD}/output Fast-DDS,2.14.4
# 需要编译python绑定时安装此依赖
mypm install --one-folder -p ${PWD}/output swig,4.3.1
```
