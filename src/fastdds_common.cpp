#include "fastdds_common.h"

namespace myframe {

bool EnsureCreateTopic(
  DomainParticipant* participant,
  const std::string& topic_name,
  Topic** topic) {
  *topic = dynamic_cast<Topic*>(
      participant->lookup_topicdescription(topic_name));

  if (*topic == nullptr) {
    *topic = participant->create_topic(
      topic_name,
      "TopicMsg",
      TOPIC_QOS_DEFAULT);
  }
  return (*topic != nullptr);
}

}  // namespace myframe
