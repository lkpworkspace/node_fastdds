/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "writer.h"

#include <iostream>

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
  std::cout << "Writer begin deconstruct\n";
  if (writer_ != nullptr) {
    publisher_->delete_datawriter(writer_);
  }
  if (publisher_ != nullptr) {
    participant_->delete_publisher(publisher_);
  }
  if (topic_ != nullptr) {
    participant_->delete_topic(topic_);
  }
  std::cout << "Writer deconstruct\n";
}

bool Writer::Init(const std::string& topic) {
  std::cout << "create writer " << topic << std::endl;

  // Create the Publisher
  publisher_ = participant_->create_publisher(
    PUBLISHER_QOS_DEFAULT, nullptr);
  if (publisher_ == nullptr) {
    return false;
  }

  // Create the Topic
  if (!EnsureCreateTopic(participant_, topic, &topic_)) {
    return false;
  }

  // Create the DataWriter
  eprosima::fastdds::dds::StatusMask dw_mask = StatusMask::all();
  writer_ = publisher_->create_datawriter(
    topic_, DATAWRITER_QOS_DEFAULT, this, dw_mask);
  if (writer_ == nullptr) {
    return false;
  }

  return true;
}

bool Writer::Write(const std::string& data) {
  if (matched_.load() > 0) {
    msg_.message(data);
    writer_->write(&msg_);
    return true;
  }
  return false;
}

void Writer::on_publication_matched(
  eprosima::fastdds::dds::DataWriter*,
  const eprosima::fastdds::dds::PublicationMatchedStatus& info) {
  if (info.current_count_change == 1) {
    matched_.store(info.total_count);
    std::cout << "Publisher matched." << std::endl;
  } else if (info.current_count_change == -1) {
    matched_.store(info.total_count);
    std::cout << "Publisher unmatched." << std::endl;
  } else {
    std::cout << info.current_count_change
      << " is not a valid value for PublicationMatchedStatus "
        "current count change." << std::endl;
  }
}

}  // namespace myframe
