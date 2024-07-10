/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "node.h"

#include <iostream>
#include <fastdds/rtps/transport/UDPv4TransportDescriptor.h>

namespace myframe {
using eprosima::fastdds::rtps::UDPv4TransportDescriptor;
using eprosima::fastdds::dds::WireProtocolConfigQos;
using eprosima::fastrtps::rtps::IPLocator;

Node::Node()
  : participant_(nullptr)
  , type_(new TopicMsgPubSubType())
{}

Node::~Node() {
  std::cout << "Node begin deconstruct\n";
  if (participant_ != nullptr) {
    DomainParticipantFactory::get_instance()->delete_participant(participant_);
    participant_ = nullptr;
  }
  std::cout << "Node deconstruct\n";
}

bool Node::Init(const std::string& name) {
  std::cout << "create node " << name << std::endl;
  DomainParticipantQos pqos = PARTICIPANT_QOS_DEFAULT;
  pqos.name(name);

  // /// config wire protocol
  // WireProtocolConfigQos wire_protocol;

  // wire_protocol.port.domainIDGain = 200;
  // wire_protocol.port.portBase = 10000;
  // wire_protocol.builtin.discovery_config.discoveryProtocol =
  //     eprosima::fastrtps::rtps::DiscoveryProtocol_t::SIMPLE;
  // wire_protocol.builtin.discovery_config.use_SIMPLE_EndpointDiscoveryProtocol =
  //     true;
  // wire_protocol.builtin.discovery_config.m_simpleEDP
  //     .use_PublicationReaderANDSubscriptionWriter = true;
  // wire_protocol.builtin.discovery_config.m_simpleEDP
  //     .use_PublicationWriterANDSubscriptionReader = true;
  // wire_protocol.builtin.discovery_config.leaseDuration.seconds = 12;
  // wire_protocol.builtin.discovery_config.leaseDuration_announcementperiod
  //     .seconds = 3;

  // eprosima::fastrtps::rtps::Locator_t locator;
  // locator.port = 0;
  // IPLocator::setIPv4(locator, "127.0.0.1");
  // locator.kind = LOCATOR_KIND_UDPv4;
  // wire_protocol.default_unicast_locator_list.push_back(locator);
  // wire_protocol.builtin.metatrafficUnicastLocatorList.push_back(locator);
  // IPLocator::setIPv4(locator, 239, 255, 0, 1);
  // wire_protocol.builtin.metatrafficMulticastLocatorList.push_back(locator);
  // pqos.wire_protocol(wire_protocol);

  /// config transport
  // pqos.transport().use_builtin_transports = false;

  // // UDPv4 transport
  // auto udp_transport = std::make_shared<UDPv4TransportDescriptor>();
  // pqos.transport().user_transports.push_back(udp_transport);
  // std::cout << "using UDPv4 transport" << std::endl;

  /// create participant
  participant_ = DomainParticipantFactory::get_instance()
    ->create_participant(0, pqos);
  if (participant_ == nullptr) {
    return false;
  }

  // Register the Type
  type_.register_type(participant_);

  return true;
}

std::shared_ptr<Reader> Node::CreateReader(
    const std::string& topic,
    std::function<
      void(const std::string& topic, const std::string& data)> func) {
  auto reader = std::make_shared<Reader>(participant_, func);
  if (!reader->Init(topic)) {
    return nullptr;
  }
  return reader;
}

std::shared_ptr<Writer> Node::CreateWriter(
    const std::string& topic) {
  auto writer = std::make_shared<Writer>(participant_);
  if (!writer->Init(topic)) {
    return nullptr;
  }
  return writer;
}

}  // namespace myframe