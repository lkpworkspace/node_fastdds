/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "reader.h"

#include <iostream>

#include "fastdds_common.h"

namespace myframe {

Reader::Reader(
  eprosima::fastdds::dds::DomainParticipant* domain,
  std::function<void(const std::string& topic, const std::string& data)> cb)
  : participant_(domain)
  , subscriber_(nullptr)
  , reader_(nullptr)
  , topic_(nullptr)
  , cb_(cb)
{}

Reader::~Reader() {
  std::cout << "Reader begin deconstruct\n";
  if (reader_ != nullptr) {
    subscriber_->delete_datareader(reader_);
  }
  if (topic_ != nullptr) {
    participant_->delete_topic(topic_);
  }
  if (subscriber_ != nullptr) {
    participant_->delete_subscriber(subscriber_);
  }
  std::cout << "Reader deconstruct\n";
}

bool Reader::Init(const std::string& topic) {
  std::cout << "create reader " << topic << std::endl;

  // Create the Subscriber
  subscriber_ = participant_->create_subscriber(
    SUBSCRIBER_QOS_DEFAULT, nullptr);
  if (subscriber_ == nullptr) {
    return false;
  }

  // Create the Topic
  if (!EnsureCreateTopic(participant_, topic, &topic_)) {
    return false;
  }

  // Create the DataReader
  eprosima::fastdds::dds::StatusMask dr_mask = StatusMask::all();
  reader_ = subscriber_->create_datareader(
    topic_, DATAREADER_QOS_DEFAULT, this, dr_mask);
  if (reader_ == nullptr) {
      return false;
  }
  name_ = topic;
  return true;
}

void Reader::on_subscription_matched(
    eprosima::fastdds::dds::DataReader*,
    const eprosima::fastdds::dds::SubscriptionMatchedStatus& info) {
  if (info.current_count_change == 1) {
    std::cout << "Subscriber matched." << std::endl;
  }
  else if (info.current_count_change == -1) {
    std::cout << "Subscriber unmatched." << std::endl;
  }
  else {
      std::cout << info.current_count_change
        << " is not a valid value for SubscriptionMatchedStatus "
          "current count change" << std::endl;
  }
}

void Reader::on_data_available(eprosima::fastdds::dds::DataReader* reader) {
  TopicMsg msg;
  SampleInfo info;
  if (reader->take_next_sample(&msg, &info) == ReturnCode_t::RETCODE_OK) {
    if (info.valid_data) {
      std::cout << "Message: " << msg.message()
        << " RECEIVED." << std::endl;
      if (cb_) {
        cb_(name_, msg.message());
      }
    }
  }
}

}  // namespace myframe
