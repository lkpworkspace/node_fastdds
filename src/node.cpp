/****************************************************************************
Copyright (c) 2019, 李柯鹏
All rights reserved.

Author: 李柯鹏 <likepeng0418@163.com>
****************************************************************************/
#include "node.h"

#include <iostream>
#include <fastdds/rtps/transport/UDPv4TransportDescriptor.h>
#include <fastdds/rtps/transport/shared_mem/SharedMemTransportDescriptor.h>

#include "myframe/log.h"

namespace myframe {
using eprosima::fastdds::rtps::UDPv4TransportDescriptor;
using eprosima::fastdds::rtps::SharedMemTransportDescriptor;
using eprosima::fastdds::dds::WireProtocolConfigQos;
using eprosima::fastrtps::rtps::IPLocator;

Node::Node()
  : participant_(nullptr)
  , type_(new TopicMsgPubSubType())
{}

Node::~Node() {
  LOG(INFO) << "Node deconstruct...";
  if (participant_ != nullptr) {
    eprosima::fastdds::dds::DomainParticipantFactory::get_instance()
      ->delete_participant(participant_);
    participant_ = nullptr;
  }
  LOG(INFO) << "Node deconstruct";
}

bool Node::Init(const NodeConfig &config) {
  LOG(INFO) << "create node " << config.name
    << ", ip " << config.ip;
  eprosima::fastdds::dds::DomainParticipantQos pqos =
    eprosima::fastdds::dds::PARTICIPANT_QOS_DEFAULT;
  pqos.name(config.name);
  std::string ip_env(config.ip);
  int domain_id = 0;

  // config wire protocol
  WireProtocolConfigQos wire_protocol;
  wire_protocol.port.domainIDGain = 200;
  wire_protocol.port.portBase = 10000;
  wire_protocol.builtin.discovery_config.discoveryProtocol =
      eprosima::fastrtps::rtps::DiscoveryProtocol_t::SIMPLE;
  wire_protocol.builtin.discovery_config.use_SIMPLE_EndpointDiscoveryProtocol =
      true;
  wire_protocol.builtin.discovery_config.m_simpleEDP
      .use_PublicationReaderANDSubscriptionWriter = true;
  wire_protocol.builtin.discovery_config.m_simpleEDP
      .use_PublicationWriterANDSubscriptionReader = true;
  wire_protocol.builtin.discovery_config.leaseDuration.seconds = 12;
  wire_protocol.builtin.discovery_config.leaseDuration_announcementperiod
      .seconds = 3;

  eprosima::fastrtps::rtps::Locator_t locator;
  locator.port = 0;
  IPLocator::setIPv4(locator, ip_env);
  locator.kind = LOCATOR_KIND_UDPv4;
  wire_protocol.default_unicast_locator_list.push_back(locator);
  // wire_protocol.builtin.metatrafficUnicastLocatorList.push_back(locator);
  IPLocator::setIPv4(locator, 239, 255, 0, 1);
  wire_protocol.builtin.metatrafficMulticastLocatorList.push_back(locator);
  pqos.wire_protocol(wire_protocol);

  // config transport
  pqos.transport().use_builtin_transports = false;
  auto udp_transport = std::make_shared<UDPv4TransportDescriptor>();
  udp_transport->sendBufferSize = 1024 * 1025 * 10;
  udp_transport->receiveBufferSize = 1024 * 1025 * 10;
  udp_transport->interfaceWhiteList.push_back(ip_env);
  pqos.transport().user_transports.push_back(udp_transport);
  LOG(INFO) << "Add UDPv4 transport";

  if (config.use_shared_memory) {
    auto shm_transport = std::make_shared<SharedMemTransportDescriptor>();
    shm_transport->segment_size(2 * 1024 * 1024);
    pqos.transport().user_transports.push_back(shm_transport);
    LOG(INFO) << "Add SharedMem transport";
  }

  /*
  Well-known port expression
  Metatraffic multicast
    PB + DG * domainId + offsetd0
  Metatraffic unicast
    PB + DG * domainId + offsetd1 + PG * participantId
  User multicast
    PB + DG * domainId + offsetd2
  User unicast
    PB + DG * domainId + offsetd3 + PG * participantId
  Discovery Server (Easy Mode)
    PB + DG * domainId + offsetd4
  */
  LOG(INFO) << "participant config "
    << "domain id " << domain_id
    << ", PB " << wire_protocol.port.portBase
    << ", DG " << wire_protocol.port.domainIDGain
    << ", PG " << wire_protocol.port.participantIDGain
    << ", offset0 " << wire_protocol.port.offsetd0
    << ", offset1 " << wire_protocol.port.offsetd1
    << ", offset2 " << wire_protocol.port.offsetd2
    << ", offset3 " << wire_protocol.port.offsetd3;

  // create participant
  eprosima::fastdds::dds::StatusMask p_mask =
    eprosima::fastdds::dds::StatusMask::all();
  // ??
  p_mask.set(9, false);
  participant_ =
    eprosima::fastdds::dds::DomainParticipantFactory::get_instance()
      ->create_participant(domain_id, pqos, &listener_, p_mask);
  if (participant_ == nullptr) {
    LOG(ERROR) << "create participant failed";
    return false;
  }

  // participant info
  const auto& participant_guid = participant_->guid();
  LOG(INFO) << "participant_guid: " << participant_guid;
  auto participant_names = participant_->get_participant_names();
  LOG(INFO) << "participant_name:";
  for (auto name : participant_names) {
    LOG(INFO) << "  " << name;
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
    LOG(ERROR) << "reader " << topic << "init failed";
    return nullptr;
  }
  return reader;
}

std::shared_ptr<Writer> Node::CreateWriter(
    const std::string& topic) {
  auto writer = std::make_shared<Writer>(participant_);
  if (!writer->Init(topic)) {
    LOG(ERROR) << "writer " << topic << "init failed";
    return nullptr;
  }
  return writer;
}

void Node::SetWriterDiscoveryCallback(
  std::function<void(const WriterDiscoveryInfo&)> func) {
  listener_.SetWriterDiscoveryCallback(func);
}

void Node::SetReaderDiscoveryCallback(
    std::function<void(const ReaderDiscoveryInfo&)> func) {
  listener_.SetReaderDiscoveryCallback(func);
}

}  // namespace myframe
