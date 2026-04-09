#!/usr/bin/python3
# -*- coding: UTF-8 -*-
"""
执行前请设置好环境变量
source myframe_setup.sh
"""
import time
import pymyframe as myframe

class ExampleNodePub2(myframe.Actor):
    def __init__(self):
        super().__init__()
        self.num = 1

    def init(self):
        print(f"{self.getActorName()} init")
        return 0

    def proc(self, msg):
        self.publish(
            f"hello, this is B2 pub msg {self.num}",
            "",
            myframe.Msg.TransMode_DDS)
        self.num += 1

class ExampleNodeSub1(myframe.Actor):
    def init(self):
        print(f"{self.getActorName()} init")
        self.subscribe(
            "actor.PyActor.example_node_pub1",
            "",
            myframe.Msg.TransMode_DDS)
        return 0

    def proc(self, msg):
        # print(f"ExampleNodeSubB1: {msg.debugString()}, data: {msg.getData()}")
        send_msg = myframe.Msg()
        send_msg.setDst("actor.PyActor.example_node_pub2")
        send_msg.setTransMode(myframe.Msg.TransMode_INTRA)
        self.send(send_msg)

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
example_node_pub2 = ExampleNodePub2()
res = app.addActor(example_node_pub2,
    """
    {
        "instance_name":"example_node_pub2"
    }
    """)
if res == False:
    exit(-1)

example_node_sub1 = ExampleNodeSub1()
res = app.addActor(example_node_sub1,
    """
    {
        "instance_name":"example_node_sub1"
    }
    """)
if res == False:
    exit(-1)

app.start()

while True:
    time.sleep(1)
