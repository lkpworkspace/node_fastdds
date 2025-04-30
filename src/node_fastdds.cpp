/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include <memory>
#include <chrono>
#include <thread>
#include <mutex>
#include <unordered_set>
#include <unordered_map>

#include <glog/logging.h>

#include "export.h"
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

  int Init(const char* param) override;

  void Proc(const std::shared_ptr<const myframe::Msg>& msg) override;

 private:
  bool LoadConfig();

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
  // value: pub obj
  std::unordered_map<std::string, std::shared_ptr<myframe::Writer>> pub_list_;

  myframe::NodeConfig node_cfg_;
  myframe::Node node_;
};

bool NodeFastDDS::LoadConfig() {
  auto config = GetConfig();
  if (config == nullptr) {
    LOG(ERROR) << "config is nullptr";
    return false;
  }
  if (config->isNull()
      || !config->isObject()) {
    LOG(ERROR) << "config param error ";
    return false;
  }
  if (!config->isMember("node_name")
      || !(*config)["node_name"].isString()) {
    LOG(ERROR) << "config has no node_name param";
    return false;
  }
  node_cfg_.name = (*config)["node_name"].asString();
  if (config->isMember("node_ip")
      && (*config)["node_ip"].isString()) {
    node_cfg_.ip = (*config)["node_ip"].asString();
  }
  if (config->isMember("use_shared_memory")
      && (*config)["use_shared_memory"].isBool()) {
    node_cfg_.use_shared_memory = (*config)["use_shared_memory"].asBool();
  }
  if (config->isMember("enable_debug_log")
      && (*config)["enable_debug_log"].isBool()) {
    enable_debug_log_ = (*config)["enable_debug_log"].asBool();
  }
  return true;
}

int NodeFastDDS::Init(const char* param) {
  (void)param;
  if (!LoadConfig()) {
    return -1;
  }
  if (!node_.Init(node_cfg_)) {
    return -1;
  }
  return 0;
}

void NodeFastDDS::Proc(const std::shared_ptr<const myframe::Msg>& msg) {
  LOG_IF(INFO, enable_debug_log_) << "node recv msg: " << *msg;
  // 收到订阅消息
  if (msg->GetType() == "SUBSCRIBE") {
    LOG(INFO) << "recv sub msg: " << *msg;
    std::lock_guard<std::mutex> lk(sub_mtx_);
    if (sub_list_.find(msg->GetDst()) == sub_list_.end()) {
      LOG(INFO) << "create reader " << msg->GetDst();
      SubInfo info;
      info.topic = msg->GetDst();
      info.reader = node_.CreateReader(
        info.topic,
        [this](const std::string& topic, const std::string& data){
          std::lock_guard<std::mutex> lk(sub_mtx_);
          if (sub_list_.find(topic) == sub_list_.end()) {
            return;
          }
          auto& sub_info = sub_list_[topic];
          auto& sub_com_list = sub_info.sub_com;
          auto app = GetApp();
          for (auto& com : sub_com_list) {
            auto send_msg = std::make_shared<myframe::Msg>();
            send_msg->SetSrc(topic);
            send_msg->SetDst(com);
            send_msg->SetData(data);
            app->Send(send_msg);
          }
        });
      if (info.reader == nullptr) {
        LOG(WARNING) << " create reader " << msg->GetDst() << " failed";
        return;
      }
      info.sub_com.insert(msg->GetSrc());
      sub_list_[info.topic] = info;
    }
    auto& info2 = sub_list_[msg->GetDst()];
    if (info2.sub_com.find(msg->GetSrc()) == info2.sub_com.end()) {
      info2.sub_com.insert(msg->GetSrc());
    }
    return;
  }

  // 收到Pub消息
  if (pub_list_.find(msg->GetDst()) == pub_list_.end()) {
    LOG(INFO) << "create writer " << msg->GetDst();
    auto writer = node_.CreateWriter(msg->GetDst());
    if (writer == nullptr) {
      LOG(WARNING) << *msg << " create writer failed";
      return;
    }
    pub_list_[msg->GetDst()] = writer;
  }
  pub_list_[msg->GetDst()]->Write(msg->GetData());
}

#include "node_test.h"
extern "C" MYFRAME_SUBMODULE_EXPORT std::shared_ptr<myframe::Actor> actor_create(
    const std::string& actor_name) {
  if (actor_name == "node") {
    return std::make_shared<NodeFastDDS>();
  }
  if (actor_name == "node_pub_test") {
    return std::make_shared<NodePubTest>();
  }
  if (actor_name == "node_sub_test") {
    return std::make_shared<NodeSubTest>();
  }
  return nullptr;
}
