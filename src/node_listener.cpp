/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "node_listener.h"
#include <iostream>

namespace myframe {

NodeListener::NodeListener()
  : eprosima::fastdds::dds::DomainParticipantListener()
{}

NodeListener::~NodeListener()
{}

void NodeListener::on_participant_discovery(
  eprosima::fastdds::dds::DomainParticipant* participant,
  eprosima::fastrtps::rtps::ParticipantDiscoveryInfo&& info,
  bool& should_be_ignored) {
  std::cout << "participant " << info.status << std::endl;
}

void NodeListener::on_subscriber_discovery(
  eprosima::fastdds::dds::DomainParticipant* participant,
  eprosima::fastrtps::rtps::ReaderDiscoveryInfo&& info) {
  std::cout << "subscriber " << info.info.topicName()
    << ", status " << info.status << std::endl;
}

void NodeListener::on_publisher_discovery(
  eprosima::fastdds::dds::DomainParticipant* participant,
  eprosima::fastrtps::rtps::WriterDiscoveryInfo&& info) {
  std::cout << "publisher " << info.info.topicName()
    << ", status " << info.status << std::endl;
  if (writer_discovery_callback_) {
    WriterDiscoveryInfo info_copy;
    switch (info.status) {
    case eprosima::fastrtps::rtps::WriterDiscoveryInfo::DISCOVERED_WRITER:
      info_copy.status = WriterDiscoveryInfo::Status::kDiscovered;
      break;
    case eprosima::fastrtps::rtps::WriterDiscoveryInfo::CHANGED_QOS_WRITER:
      info_copy.status = WriterDiscoveryInfo::Status::kChangeQOS;
      break;
    case eprosima::fastrtps::rtps::WriterDiscoveryInfo::REMOVED_WRITER:
      info_copy.status = WriterDiscoveryInfo::Status::kRemove;
      break;
    case eprosima::fastrtps::rtps::WriterDiscoveryInfo::IGNORED_WRITER:
      info_copy.status = WriterDiscoveryInfo::Status::kIgnore;
      break;
    }
    info_copy.topic_name = info.info.topicName();
    writer_discovery_callback_(info_copy);
  }
}

void NodeListener::SetWriterDiscoveryCallback(
    std::function<void(const WriterDiscoveryInfo&)> cb) {
  writer_discovery_callback_ = cb;
}

}  // namespace myframe
