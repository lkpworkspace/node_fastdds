/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include <memory>

#include <glog/logging.h>

#include "myframe/msg.h"
#include "myframe/actor.h"

std::string g_other_com_name{"actor.other.process"};

/*
// for sub
{
  "type":"library",
  "lib":"libnode_fastdds.so",
  "actor":{
    "node":[
      {
        "instance_name":"fastdds",
        "instance_config":{
          "node_name":"fastdds"
        }
      }
    ],
    "node_sub_test":[
      {
        "instance_name":"sub_test"
      }
    ]
  }
}

// for pub
{
  "type":"library",
  "lib":"libnode_fastdds.so",
  "actor":{
    "node":[
      {
        "instance_name":"fastdds",
        "instance_config":{
          "node_name":"fastdds"
        }
      }
    ],
    "node_pub_test":[
      {
        "instance_name":"pub_test"
      }
    ]
  }
}
*/

/**
  订阅其他进程组件消息
*/
class NodeSubTest : public myframe::Actor {
 public:
  int Init(const char* param) override;

  void Proc(const std::shared_ptr<const myframe::Msg>& msg) override;
};

int NodeSubTest::Init(const char* param) {
  (void)param;
  Subscribe(g_other_com_name);
  return 0;
}

void NodeSubTest::Proc(const std::shared_ptr<const myframe::Msg>& msg) {
  LOG(INFO) << *msg;
}


/**
  发布消息给其他进程组件
*/
class NodePubTest : public myframe::Actor {
 public:
  int Init(const char* param) override;

  void Proc(const std::shared_ptr<const myframe::Msg>& msg) override;
};

int NodePubTest::Init(const char* param) {
  (void)param;
  Timeout("1000ms", 100);
  return 0;
}

void NodePubTest::Proc(const std::shared_ptr<const myframe::Msg>& msg) {
  auto mailbox = GetMailbox();
  auto send_msg = std::make_shared<myframe::Msg>();
  send_msg->SetDst(g_other_com_name);
  send_msg->SetSrc(GetActorName());
  send_msg->SetData("hello,world");
  mailbox->Send(send_msg);
  Timeout("1000ms", 100);
}
