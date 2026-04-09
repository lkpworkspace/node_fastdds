/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "node_fastdds.h"
#include "myframe/common.h"
#include "export.h"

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

int NodeFastDDS::Init() {
  if (!LoadConfig()) {
    return -1;
  }
  node_.SetWriterDiscoveryCallback(
    std::bind(&NodeFastDDS::OnWriterDiscovery, this, std::placeholders::_1));
  node_.SetReaderDiscoveryCallback(
    std::bind(&NodeFastDDS::OnReaderDiscovery, this, std::placeholders::_1));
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
    CreateReader(msg->GetDst(), msg->GetSrc());
    return;
  }

  // 收到Pub消息
  if (pub_list_.find(msg->GetSrc()) == pub_list_.end()) {
    LOG(INFO) << "create writer " << msg->GetSrc();
    auto writer = node_.CreateWriter(msg->GetSrc());
    if (writer == nullptr) {
      LOG(WARNING) << *msg << " create writer failed";
      return;
    }
    PubInfo pub_info;
    pub_info.topic = msg->GetSrc();
    pub_info.writer = writer;
    pub_list_[msg->GetSrc()] = pub_info;
  }
  auto writer = pub_list_[msg->GetSrc()].writer;
  if (!writer->Write(msg->GetData())) {
    LOG(ERROR) << "write msg failed";
  }
}

void NodeFastDDS::CreateReader(
  const std::string& topic,
  const std::string& sub_com_name) {
  std::lock_guard<std::mutex> lk(sub_mtx_);
  if (sub_list_.find(topic) == sub_list_.end()) {
    LOG(INFO) << "create reader " << topic;
    SubInfo info;
    info.topic = topic;
    info.reader = node_.CreateReader(
      info.topic,
      std::bind(&NodeFastDDS::OnReaderMsg, this,
        std::placeholders::_1, std::placeholders::_2));
    if (info.reader == nullptr) {
      LOG(ERROR) << " create reader " << topic << " failed";
      return;
    }
    info.sub_com.insert(sub_com_name);
    sub_list_[info.topic] = info;
  } else if (!sub_com_name.empty()) {
    auto& info = sub_list_[topic];
    if (info.sub_com.find(sub_com_name) == info.sub_com.end()) {
      info.sub_com.insert(sub_com_name);
    }
  }
  return;
}

void NodeFastDDS::OnReaderMsg(const std::string& topic, const std::string& data) {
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
    send_msg->SetTransMode(myframe::Msg::TransMode::kIntra);
    app->Send(send_msg);
  }
}

void NodeFastDDS::OnWriterDiscovery(const myframe::WriterDiscoveryInfo& info) {
  // 获得当前进程的所有组件
  auto app = GetApp();
  if (app == nullptr) {
    return;
  }
  // 组件析构主线程会调用该函数造成死锁，这里判断运行状态避免死锁
  if (app->GetState() != myframe::App::State::kRunning) {
    return;
  }
  // ...
}

void NodeFastDDS::OnReaderDiscovery(const myframe::ReaderDiscoveryInfo& info) {
  // 获得当前进程的所有组件
  auto app = GetApp();
  if (app == nullptr) {
    return;
  }
  // 组件析构主线程会调用该函数造成死锁，这里判断运行状态避免死锁
  if (app->GetState() != myframe::App::State::kRunning) {
    return;
  }
  // ...
}

extern "C" MYFRAME_SUBMODULE_EXPORT std::shared_ptr<myframe::Actor> actor_create(
    const std::string& actor_name) {
  if (actor_name == "node") {
    return std::make_shared<NodeFastDDS>();
  }
  return nullptr;
}
