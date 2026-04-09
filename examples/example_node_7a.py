#!/usr/bin/python3
# -*- coding: UTF-8 -*-
"""
执行前请设置好环境变量
source myframe_setup.sh
"""
import time
import pymyframe as myframe

class ExampleNodePub(myframe.Actor):
    def __init__(self):
        super().__init__()
        self.num = 1

    def init(self):
        print(f"{self.getActorName()} init")
        self.timeout("pub", 1000)
        return 0

    def proc(self, msg):
        if msg.getType() == "TIMER":
            self.publish(
                f"hello, this is A pub msg {self.num}",
                "",
                myframe.Msg.TransMode_HYBRID)
            self.num += 1
            self.timeout("pub", 1000)

class ExampleNodeSub(myframe.Actor):
    def init(self):
        print(f"{self.getActorName()} init")
        self.subscribe(
            "actor.PyActor.example_node_pub",
            "",
            myframe.Msg.TransMode_INTRA)
        return 0

    def proc(self, msg):
        print(f"ExampleNodeSubA: {msg.debugString()}, data: {msg.getData()}")

# 初始化
app = myframe.App()
app_conf = myframe.AppConf()
app_conf.setLogDir("")
res = app.init(app_conf)
if res == False:
    exit(-1)

# 加载service目录中的node组件
res = app.loadServiceFromFile("service/node_fastdds.json")
if res == False:
    exit(-1)

# 添加actor对象到框架中
# 注意不要销毁actor对象否则会导致调用异常
example_node_pub = ExampleNodePub()
res = app.addActor(example_node_pub,
    """
    {
        "instance_name":"example_node_pub"
    }
    """)
if res == False:
    exit(-1)

example_node_sub = ExampleNodeSub()
res = app.addActor(example_node_sub,
    """
    {
        "instance_name":"example_node_sub"
    }
    """)
if res == False:
    exit(-1)

app.start()

while True:
    time.sleep(1)
