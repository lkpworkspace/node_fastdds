#!/usr/bin/python3
# -*- coding: UTF-8 -*-

import time
import myframe_setup
import pymyframe as myframe

class ExampleNodePub1(myframe.Actor):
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
                f"hello, this is A1x pub msg {self.num}",
                "x",
                myframe.Msg.TransMode_DDS)
            self.publish(
                f"hello, this is A1y pub msg {self.num}",
                "y",
                myframe.Msg.TransMode_DDS)
            self.num += 1
            self.timeout("pub", 1000)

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
example_node_pub1 = ExampleNodePub1()
res = app.addActor(example_node_pub1,
    """
    {
        "instance_name":"example_node_pub1"
    }
    """)
if res == False:
    exit(-1)

app.start()

while True:
    time.sleep(1)
