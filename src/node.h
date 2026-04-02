/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#pragma once
#include <string>
#include <memory>
#include <functional>

#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>
#include <fastdds/dds/subscriber/DataReaderListener.hpp>
#include <fastdds/dds/subscriber/qos/DataReaderQos.hpp>
#include <fastdds/dds/subscriber/SampleInfo.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/publisher/DataWriterListener.hpp>

#include "reader.h"
#include "writer.h"
#include "node_listener.h"

namespace myframe {

struct NodeConfig {
  NodeConfig()
    : ip("127.0.0.1")
    , use_shared_memory(false)
  {}

  std::string name;
  std::string ip;
  bool use_shared_memory;
};

class Node {
 public:
  Node();
  ~Node();

  bool Init(const NodeConfig& config);

  std::shared_ptr<Reader> CreateReader(
    const std::string& topic,
    std::function<
      void(const std::string& topic, const std::string& data)> func);

  std::shared_ptr<Writer> CreateWriter(
    const std::string& topic);

  void SetWriterDiscoveryCallback(
    std::function<void(const WriterDiscoveryInfo&)> func);

  void SetReaderDiscoveryCallback(
    std::function<void(const ReaderDiscoveryInfo&)> func);

 private:
  eprosima::fastdds::dds::DomainParticipant* participant_;
  eprosima::fastdds::dds::TypeSupport type_;
  NodeListener listener_;
};

}  // namespace myframe
