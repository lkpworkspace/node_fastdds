#!/usr/bin/python3
# -*- coding: UTF-8 -*-
"""
执行前请设置好环境变量
source myframe_setup.sh
"""
import time
import pymyframe as myframe

class ExampleNodePub1(myframe.Actor):
    def __init__(self):
        super().__init__()
        self.num = 0
        self.need_timer = True
        self.last_time = time.time()

    def init(self):
        print(f"{self.getActorName()} init")
        self.timeout("pub", 1000)
        return 0
    
    def printMsgCntPerSec(self):
        # 每隔10秒采样1次，计算传输消息速度
        if time.time() - self.last_time > 10.0:
            print(f'trans msg {self.num / 10} cnt/s')
            self.last_time = time.time()
            self.num = 0

    def proc(self, msg):
        # print(f"ExampleNodePubA1: {msg.debugString()}, data: {msg.getData()}")
        if msg.getType() == 'TIMER' or msg.getSrc() == 'actor.PyActor.example_node_sub2':
            self.publish(
                f"hello, this is A1 pub msg {self.num}",
                "",
                myframe.Msg.TransMode_DDS)
            self.num += 1
            self.printMsgCntPerSec()
        if msg.getSrc() == 'actor.PyActor.example_node_sub2':
            self.need_timer = False
        if msg.getType() == 'TIMER' and self.need_timer:
            self.timeout("pub", 1000)

class ExampleNodeSub2(myframe.Actor):
    def init(self):
        print(f"{self.getActorName()} init")
        self.subscribe(
            "actor.PyActor.example_node_pub2",
            "",
            myframe.Msg.TransMode_DDS)
        return 0

    def proc(self, msg):
        # print(f"ExampleNodeSubA2: {msg.debugString()}, data: {msg.getData()}")
        send_msg = myframe.Msg()
        send_msg.setDst("actor.PyActor.example_node_pub1")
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
example_node_pub1 = ExampleNodePub1()
res = app.addActor(example_node_pub1,
    """
    {
        "instance_name":"example_node_pub1"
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
