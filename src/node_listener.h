/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#pragma once
#include <fastdds/dds/domain/DomainParticipantListener.hpp>

namespace myframe {

struct WriterDiscoveryInfo {
  enum class Status : uint8_t {
    kDiscovered = 0,
    kChangeQOS = 1,
    kRemove = 2,
    kIgnore = 3,
  };
  Status status;
  std::string topic_name;
};

struct ReaderDiscoveryInfo {
  enum class Status : uint8_t {
    kDiscovered = 0,
    kChangeQOS = 1,
    kRemove = 2,
    kIgnore = 3,
  };
  Status status;
  std::string topic_name;
};

class NodeListener : public eprosima::fastdds::dds::DomainParticipantListener {
 public:
  NodeListener();
  ~NodeListener() override;

  void on_participant_discovery(
    eprosima::fastdds::dds::DomainParticipant* participant,
    eprosima::fastrtps::rtps::ParticipantDiscoveryInfo&& info,
    bool& should_be_ignored) override;

  void on_subscriber_discovery(
    eprosima::fastdds::dds::DomainParticipant* participant,
    eprosima::fastrtps::rtps::ReaderDiscoveryInfo&& info) override;

  void on_publisher_discovery(
    eprosima::fastdds::dds::DomainParticipant* participant,
    eprosima::fastrtps::rtps::WriterDiscoveryInfo&& info) override;
  
  void SetWriterDiscoveryCallback(
    std::function<void(const WriterDiscoveryInfo&)> cb);

  void SetReaderDiscoveryCallback(
    std::function<void(const ReaderDiscoveryInfo&)> cb);

 private:
  std::function<void(const WriterDiscoveryInfo&)> writer_discovery_callback_;
  std::function<void(const ReaderDiscoveryInfo&)> reader_discovery_callback_;
};

std::ostream& operator<<(std::ostream& os, const WriterDiscoveryInfo& obj);
std::ostream& operator<<(std::ostream& os, const ReaderDiscoveryInfo& obj);

}  // namespace myframe
