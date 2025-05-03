/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "node_fastdds.h"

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
  node_.SetWriterDiscoveryCallback(
    std::bind(&NodeFastDDS::OnWriterDiscovery, this, std::placeholders::_1));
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
  if (pub_list_.find(msg->GetDst()) == pub_list_.end()) {
    LOG(INFO) << "create writer " << msg->GetDst();
    auto writer = node_.CreateWriter(msg->GetDst());
    if (writer == nullptr) {
      LOG(WARNING) << *msg << " create writer failed";
      return;
    }
    PubInfo pub_info;
    pub_info.topic = msg->GetDst();
    pub_info.writer = writer;
    pub_list_[msg->GetDst()] = pub_info;
  }
  pub_list_[msg->GetDst()].writer->Write(msg->GetData());
}

void NodeFastDDS::CreateReader(
  const std::string& topic,
  const std::string& sub_com) {
  std::lock_guard<std::mutex> lk(sub_mtx_);
  if (sub_list_.find(topic) == sub_list_.end()) {
    LOG(INFO) << "create reader " << topic;
    SubInfo info;
    info.topic = topic;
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
      LOG(ERROR) << " create reader " << topic << " failed";
      return;
    }
    info.sub_com.insert(topic);
    sub_list_[info.topic] = info;
  }
  if (!sub_com.empty()) {
    auto& info = sub_list_[topic];
    if (info.sub_com.find(sub_com) == info.sub_com.end()) {
      info.sub_com.insert(sub_com);
    }
  }
  return;
}

void NodeFastDDS::OnWriterDiscovery(const myframe::WriterDiscoveryInfo& info) {
  LOG(INFO) << "writer discovery: " << info.topic_name
    << ", status: " << static_cast<int>(info.status);
  // 获得当前进程的所有组件
  auto app = GetApp();
  if (app == nullptr) {
    return;
  }
  // 组件析构主线程会调用该函数造成死锁，这里判断运行状态避免死锁
  if (app->GetState() != myframe::App::State::kRunning) {
    return;
  }
  auto addr_list = app->GetAllUserModAddr();
  // 判断本进程是否存在该组件
  bool exist_com = false;
  LOG_IF(INFO, enable_debug_log_) << "user mod:";
  for (size_t i = 0; i < addr_list.size(); ++i) {
    LOG_IF(INFO, enable_debug_log_) << "--- " << addr_list[i];
    if (addr_list[i] == info.topic_name) {
      exist_com = true;
      break;
    }
  }
  if (!exist_com) {
    LOG_IF(WARNING, enable_debug_log_) << "not found " << info.topic_name;
    return;
  }
  // 判断writer状态
  if (info.status == myframe::WriterDiscoveryInfo::Status::kDiscovered) {
    // 创建reader
    CreateReader(info.topic_name, "");
  } else if (info.status == myframe::WriterDiscoveryInfo::Status::kRemove) {
    // 删除reader
    // TODO
  } else {
    // nothing
  }
}

#include "node_test.h"
extern "C" MYFRAME_SUBMODULE_EXPORT std::shared_ptr<myframe::Actor> actor_create(
    const std::string& actor_name) {
  if (actor_name == "node") {
    return std::make_shared<NodeFastDDS>();
  }
  if (actor_name == "NodePubTest") {
    return std::make_shared<NodePubTest>();
  }
  if (actor_name == "NodeSubTest") {
    return std::make_shared<NodeSubTest>();
  }
  return nullptr;
}
