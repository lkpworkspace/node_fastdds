/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "writer.h"

#include <iostream>

#include "myframe/log.h"
#include "fastdds_common.h"

namespace myframe {

Writer::Writer(eprosima::fastdds::dds::DomainParticipant* domain)
  : participant_(domain)
  , publisher_(nullptr)
  , topic_(nullptr)
  , writer_(nullptr)
  , matched_(0)
{}

Writer::~Writer() {
  LOG(INFO) << "Writer begin deconstruct";
  if (writer_ != nullptr) {
    publisher_->delete_datawriter(writer_);
  }
  if (publisher_ != nullptr) {
    participant_->delete_publisher(publisher_);
  }
  if (topic_ != nullptr) {
    participant_->delete_topic(topic_);
  }
  LOG(INFO) << "Writer deconstruct";
}

bool Writer::Init(const std::string& topic) {
  // Create the Publisher
  publisher_ = participant_->create_publisher(
    PUBLISHER_QOS_DEFAULT, nullptr);
  if (publisher_ == nullptr) {
    LOG(ERROR) << "create dds publisher failed";
    return false;
  }

  // Create the Topic
  if (!EnsureCreateTopic(participant_, topic, &topic_)) {
    LOG(ERROR) << "create dds writer topic " << topic << " failed";
    return false;
  }

  // Create the DataWriter
  eprosima::fastdds::dds::StatusMask dw_mask = StatusMask::all();
  writer_ = publisher_->create_datawriter(
    topic_, DATAWRITER_QOS_DEFAULT, this, dw_mask);
  if (writer_ == nullptr) {
    LOG(ERROR) << "create dds writer failed";
    return false;
  }

  return true;
}

bool Writer::Write(const std::string& data) {
  if (matched_.load() > 0) {
    msg_.message(data);
    return writer_->write(&msg_);
  }
  // 未匹配发送算成功
  return true;
}

void Writer::on_publication_matched(
  eprosima::fastdds::dds::DataWriter*,
  const eprosima::fastdds::dds::PublicationMatchedStatus& info) {
  if (info.current_count_change == 1) {
    matched_.store(info.current_count);
    LOG(INFO) << "Publisher matched " << matched_.load();
  } else if (info.current_count_change == -1) {
    matched_.store(info.current_count);
    LOG(INFO) << "Publisher unmatched " << matched_.load();
  } else {
    LOG(INFO) << info.current_count_change
      << " is not a valid value for PublicationMatchedStatus "
        "current count change.";
  }
}

}  // namespace myframe
