/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "node_listener.h"
#include <iostream>
#include <sstream>

#include <glog/logging.h>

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
  std::string status;
  if (info.status == eprosima::fastrtps::rtps::ParticipantDiscoveryInfo::DISCOVERED_PARTICIPANT) {
    status = "DISCOVERED_PARTICIPANT";
  }
  if (info.status == eprosima::fastrtps::rtps::ParticipantDiscoveryInfo::REMOVED_PARTICIPANT) {
    status = "REMOVED_PARTICIPANT";
  }
  if (info.status == eprosima::fastrtps::rtps::ParticipantDiscoveryInfo::CHANGED_QOS_PARTICIPANT) {
    status = "CHANGED_QOS_PARTICIPANT";
  }
  if (info.status == eprosima::fastrtps::rtps::ParticipantDiscoveryInfo::DROPPED_PARTICIPANT) {
    status = "DROPPED_PARTICIPANT";
  }
  if (info.status == eprosima::fastrtps::rtps::ParticipantDiscoveryInfo::IGNORED_PARTICIPANT) {
    status = "IGNORED_PARTICIPANT";
  }
  LOG(INFO) << "participant " << status;
}

void NodeListener::on_subscriber_discovery(
    eprosima::fastdds::dds::DomainParticipant* participant,
    eprosima::fastrtps::rtps::ReaderDiscoveryInfo&& info) {
  ReaderDiscoveryInfo info_copy;
  switch (info.status) {
    case eprosima::fastrtps::rtps::ReaderDiscoveryInfo::DISCOVERED_READER:
    info_copy.status = ReaderDiscoveryInfo::Status::kDiscovered;
    break;
    case eprosima::fastrtps::rtps::ReaderDiscoveryInfo::CHANGED_QOS_READER:
    info_copy.status = ReaderDiscoveryInfo::Status::kChangeQOS;
    break;
    case eprosima::fastrtps::rtps::ReaderDiscoveryInfo::REMOVED_READER:
    info_copy.status = ReaderDiscoveryInfo::Status::kRemove;
    break;
    case eprosima::fastrtps::rtps::ReaderDiscoveryInfo::IGNORED_READER:
    info_copy.status = ReaderDiscoveryInfo::Status::kIgnore;
    break;
  }
  info_copy.topic_name = info.info.topicName();
  LOG(INFO) << info_copy;
  if (reader_discovery_callback_) {
    reader_discovery_callback_(info_copy);
  }
}

void NodeListener::on_publisher_discovery(
    eprosima::fastdds::dds::DomainParticipant* participant,
    eprosima::fastrtps::rtps::WriterDiscoveryInfo&& info) {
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
  LOG(INFO) << info_copy;
  if (writer_discovery_callback_) {
    writer_discovery_callback_(info_copy);
  }
}

void NodeListener::SetWriterDiscoveryCallback(
    std::function<void(const WriterDiscoveryInfo&)> cb) {
  writer_discovery_callback_ = cb;
}

void NodeListener::SetReaderDiscoveryCallback(
    std::function<void(const ReaderDiscoveryInfo&)> cb) {
  reader_discovery_callback_ = cb;
}

std::ostream& operator<<(std::ostream& os, const WriterDiscoveryInfo& obj) {
  os << "topic " << obj.topic_name;
  if (obj.status == WriterDiscoveryInfo::Status::kDiscovered) {
    os << " DISCOVERED_WRITER";
  }
  if (obj.status == WriterDiscoveryInfo::Status::kRemove) {
    os << " REMOVED_WRITER";
  }
  if (obj.status == WriterDiscoveryInfo::Status::kChangeQOS) {
    os << " CHANGED_QOS_WRITER";
  }
  if (obj.status == WriterDiscoveryInfo::Status::kIgnore) {
    os << " IGNORED_WRITER";
  }
  return os;
}

std::ostream& operator<<(std::ostream& os, const ReaderDiscoveryInfo& obj) {
  os << "topic " << obj.topic_name;
  if (obj.status == ReaderDiscoveryInfo::Status::kDiscovered) {
    os << " DISCOVERED_READER";
  }
  if (obj.status == ReaderDiscoveryInfo::Status::kRemove) {
    os << " REMOVED_READER";
  }
  if (obj.status == ReaderDiscoveryInfo::Status::kChangeQOS) {
    os << " CHANGED_QOS_READER";
  }
  if (obj.status == ReaderDiscoveryInfo::Status::kIgnore) {
    os << " IGNORED_READER";
  }
  return os;
}

}  // namespace myframe
