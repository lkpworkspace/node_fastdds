/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#pragma once
#include <memory>
#include <chrono>
#include <thread>
#include <mutex>
#include <unordered_set>
#include <unordered_map>

#include <glog/logging.h>

#include "myframe/msg.h"
#include "myframe/actor.h"
#include "myframe/app.h"

#include "node.h"

/**
1. 接收到框架消息
  a. 如果没有对应的topic就创建并发送消息，
     有对应topic就直接发送消息
2. 接收到框架订阅消息
  a. 创建订阅topic，并将订阅地址保存
3. 接收到外部消息
  a. 解析消息并发送给订阅地址列表
*/
class NodeFastDDS : public myframe::Actor {
 public:
  NodeFastDDS() = default;
  virtual ~NodeFastDDS() {
    sub_list_.clear();
    pub_list_.clear();
    LOG(INFO) << "NodeFastDDS deconstruct";
  }

  int Init() override;

  void Proc(const std::shared_ptr<const myframe::Msg>& msg) override;

 private:
  bool LoadConfig();
  void OnWriterDiscovery(const myframe::WriterDiscoveryInfo& info);
  void OnReaderDiscovery(const myframe::ReaderDiscoveryInfo& info);
  void OnReaderMsg(const std::string& topic, const std::string& data);
  void CreateReader(const std::shared_ptr<const myframe::Msg>& msg);
  void Write(const std::shared_ptr<const myframe::Msg>& msg);
  std::string GetTopicName(
    const std::shared_ptr<const myframe::Msg>& msg,
    bool sub_msg);
  bool GetComMsgName(
    const std::string& topic_name,
    std::string* com_name,
    std::string* msg_name);

  bool enable_debug_log_{false};

  // sub list
  // key: topic
  // value: sub info
  std::mutex sub_mtx_;
  struct SubInfo {
    std::string topic;
    std::unordered_set<std::string> sub_com;
    std::shared_ptr<myframe::Reader> reader;
  };
  std::unordered_map<std::string, SubInfo> sub_list_;

  // pub list
  // key: topic
  // value: pub info
  struct PubInfo {
    std::string topic;
    std::shared_ptr<myframe::Writer> writer;
  };
  std::unordered_map<std::string, PubInfo> pub_list_;

  myframe::NodeConfig node_cfg_;
  myframe::Node node_;
};
