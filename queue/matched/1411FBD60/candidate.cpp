// bgs::protocol::channel::v2::membership::ChannelAddedNotification::SerializeWithCachedSizes, as protoc wrote it in channel_membership_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_membership_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411FBD60
void bgs::protocol::channel::v2::membership::ChannelAddedNotification::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.v2.membership.ChannelAddedNotification)
  // optional .bgs.protocol.account.v1.GameAccountHandle agent_id = 1;
  if (has_agent_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->agent_id(), output);
  }

  // optional .bgs.protocol.account.v1.GameAccountHandle subscriber_id = 2;
  if (has_subscriber_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->subscriber_id(), output);
  }

  // optional .bgs.protocol.channel.v2.ChannelDescription membership = 3;
  if (has_membership()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->membership(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.v2.membership.ChannelAddedNotification)
}
