#!/usr/bin/python3
# -*- coding: UTF-8 -*-

import time
import myframe_setup
import pymyframe as myframe

class ExampleNodeSub1(myframe.Actor):
    def init(self):
        print(f"{self.getActorName()} init")
        self.subscribe(
            "actor.PyActor.example_node_pub1",
            "x",
            myframe.Msg.TransMode_DDS)
        return 0

    def proc(self, msg):
        print(f"ExampleNodeSubB1: {msg.debugString()}, data: {msg.getData()}")

class ExampleNodeSub2(myframe.Actor):
    def init(self):
        print(f"{self.getActorName()} init")
        self.subscribe(
            "actor.PyActor.example_node_pub1",
            "y",
            myframe.Msg.TransMode_DDS)
        return 0

    def proc(self, msg):
        print(f"ExampleNodeSubB2: {msg.debugString()}, data: {msg.getData()}")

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

example_node_sub1 = ExampleNodeSub1()
res = app.addActor(example_node_sub1,
    """
    {
        "instance_name":"example_node_sub1"
    }
    """)
if res == False:
    exit(-1)

example_node_sub2 = ExampleNodeSub2()
res = app.addActor(example_node_sub2,
    """
    {
        "instance_name":"example_node_sub2"
    }
    """)
if res == False:
    exit(-1)

app.start()

while True:
    time.sleep(1)
