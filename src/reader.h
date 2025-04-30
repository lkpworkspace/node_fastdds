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

namespace myframe {

class Reader : public eprosima::fastdds::dds::DataReaderListener {
 public:
  Reader(
    eprosima::fastdds::dds::DomainParticipant* domain,
    std::function<void(const std::string& topic, const std::string& data)> cb);
  virtual ~Reader();

  bool Init(const std::string& topic);

  void on_subscription_matched(
      eprosima::fastdds::dds::DataReader*,
      const eprosima::fastdds::dds::SubscriptionMatchedStatus& info) override;

  void on_data_available(eprosima::fastdds::dds::DataReader* reader) override;

 private:
  eprosima::fastdds::dds::DomainParticipant* participant_;

  eprosima::fastdds::dds::Subscriber* subscriber_;
  eprosima::fastdds::dds::DataReader* reader_;
  eprosima::fastdds::dds::Topic* topic_;

  std::string name_;
  std::function<void(const std::string& topic, const std::string& data)> cb_;
};

}  // namespace myframe
