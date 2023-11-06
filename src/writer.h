/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#pragma once

#include "topic_msgPubSubTypes.h"

#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/publisher/DataWriterListener.hpp>

using namespace eprosima::fastdds::dds;

namespace myframe {

class Writer : public DataWriterListener {
 public:
  Writer(DomainParticipant* domain);
  virtual ~Writer();

  bool Init(const std::string& topic);

  bool Write(const std::string& data);

  void on_publication_matched(
    DataWriter*,
    const PublicationMatchedStatus& info) override;

private:
  DomainParticipant* participant_;

  Publisher* publisher_;
  Topic* topic_;
  DataWriter* writer_;

  TopicMsg msg_;
  std::atomic_int matched_;
};

}  // namespace myframe
