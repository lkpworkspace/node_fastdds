/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#pragma once
#include <functional>

#include "topic_msgPubSubTypes.h"

#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>
#include <fastdds/dds/subscriber/DataReaderListener.hpp>
#include <fastdds/dds/subscriber/qos/DataReaderQos.hpp>
#include <fastdds/dds/subscriber/SampleInfo.hpp>

using namespace eprosima::fastdds::dds;

namespace myframe {

class Reader : public DataReaderListener {
 public:
  Reader(
    DomainParticipant* domain,
    std::function<void(const std::string& topic, const std::string& data)> cb);
  virtual ~Reader();

  bool Init(const std::string& topic);

  void on_subscription_matched(
      DataReader*,
      const SubscriptionMatchedStatus& info) override;

  void on_data_available(DataReader* reader) override;

 private:
  DomainParticipant* participant_;

  Subscriber* subscriber_;
  DataReader* reader_;
  Topic* topic_;

  std::string name_;
  std::function<void(const std::string& topic, const std::string& data)> cb_;
};

}  // namespace myframe
