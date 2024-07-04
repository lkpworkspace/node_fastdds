/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "node.h"

#include <iostream>

namespace myframe {

Node::Node()
  : participant_(nullptr)
  , type_(new TopicMsgPubSubType())
{}

Node::~Node() {
  std::cout << "Node begin deconstruct\n";
  if (participant_ != nullptr) {
    DomainParticipantFactory::get_instance()->delete_participant(participant_);
    participant_ = nullptr;
  }
  std::cout << "Node deconstruct\n";
}

bool Node::Init(const std::string& name) {
  std::cout << "create node " << name << std::endl;
  DomainParticipantQos pqos = PARTICIPANT_QOS_DEFAULT;
  pqos.name(name);
  participant_ = DomainParticipantFactory::get_instance()
    ->create_participant(0, pqos);
  if (participant_ == nullptr) {
    return false;
  }

  // Register the Type
  type_.register_type(participant_);

  return true;
}

std::shared_ptr<Reader> Node::CreateReader(
    const std::string& topic,
    std::function<
      void(const std::string& topic, const std::string& data)> func) {
  auto reader = std::make_shared<Reader>(participant_, func);
  if (!reader->Init(topic)) {
    return nullptr;
  }
  return reader;
}

std::shared_ptr<Writer> Node::CreateWriter(
    const std::string& topic) {
  auto writer = std::make_shared<Writer>(participant_);
  if (!writer->Init(topic)) {
    return nullptr;
  }
  return writer;
}

}  // namespace myframe