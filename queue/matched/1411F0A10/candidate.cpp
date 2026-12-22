// bgs::protocol::channel::v2::MemberRemovedNotification::SerializeWithCachedSizes, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411F0A10
void bgs::protocol::channel::v2::MemberRemovedNotification::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.v2.MemberRemovedNotification)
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

  // optional .bgs.protocol.channel.v2.ChannelId channel_id = 3;
  if (has_channel_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->channel_id(), output);
  }

  // optional .bgs.protocol.account.v1.GameAccountHandle member_id = 4;
  if (has_member_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->member_id(), output);
  }

  // optional uint32 reason = 5;
  if (has_reason()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(5, this->reason(), output);
  }

  // optional uint64 member_account_id = 6;
  if (has_member_account_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(6, this->member_account_id(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.v2.MemberRemovedNotification)
}
