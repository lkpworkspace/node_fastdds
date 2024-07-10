#pragma once
#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>

namespace myframe {
using namespace eprosima::fastdds::dds;

bool EnsureCreateTopic(
  DomainParticipant* participant,
  const std::string& topic_name,
  Topic** topic);

}  // end namespace myframe
