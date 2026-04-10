/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "reader.h"

#include <iostream>

#include "myframe/log.h"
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
  LOG(INFO) << "Reader begin deconstruct";
  if (reader_ != nullptr) {
    subscriber_->delete_datareader(reader_);
  }
  if (topic_ != nullptr) {
    participant_->delete_topic(topic_);
  }
  if (subscriber_ != nullptr) {
    participant_->delete_subscriber(subscriber_);
  }
  LOG(INFO) << "Reader deconstruct";
}

bool Reader::Init(const std::string& topic) {
  // Create the Subscriber
  subscriber_ = participant_->create_subscriber(
    SUBSCRIBER_QOS_DEFAULT, nullptr);
  if (subscriber_ == nullptr) {
    LOG(ERROR) << "create dds subscriber failed";
    return false;
  }

  // Create the Topic
  if (!EnsureCreateTopic(participant_, topic, &topic_)) {
    LOG(ERROR) << "create dds reader topic " << topic << " failed";
    return false;
  }

  // Create the DataReader
  eprosima::fastdds::dds::StatusMask dr_mask = StatusMask::all();
  reader_ = subscriber_->create_datareader(
    topic_, DATAREADER_QOS_DEFAULT, this, dr_mask);
  if (reader_ == nullptr) {
    LOG(ERROR) << "create dds reader failed";
    return false;
  }
  name_ = topic;
  return true;
}

void Reader::on_subscription_matched(
    eprosima::fastdds::dds::DataReader*,
    const eprosima::fastdds::dds::SubscriptionMatchedStatus& info) {
  if (info.current_count_change == 1) {
    LOG(INFO) << "Subscriber " << name_ << " matched " << info.current_count;
  }
  else if (info.current_count_change == -1) {
    LOG(INFO) << "Subscriber " << name_ << " unmatched " << info.current_count;
  }
  else {
    LOG(WARNING) << info.current_count_change
      << " is not a valid value for SubscriptionMatchedStatus "
        "current count change";
  }
}

void Reader::on_data_available(eprosima::fastdds::dds::DataReader* reader) {
  TopicMsg msg;
  SampleInfo info;
  if (reader->take_next_sample(&msg, &info) != ReturnCode_t::RETCODE_OK) {
    return;
  }
  if (!info.valid_data) {
    return;
  }
  auto writer_guid = info.sample_identity.writer_guid();
  auto local_guid = participant_->guid();
  if (writer_guid.guidPrefix == local_guid.guidPrefix) {
    // 忽略同一个participant(本进程)发送的消息
    return;
  }
  if (cb_) {
    cb_(name_, msg.message());
  } else {
    LOG(INFO) << "Message: " << msg.message() << " RECEIVED.";
  }
}

}  // namespace myframe
