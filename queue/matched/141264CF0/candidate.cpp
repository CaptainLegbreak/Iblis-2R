// bgs::protocol::channel::v2::server::MemberRemovedNotification::SerializeWithCachedSizes, as protoc wrote it in channel_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141264CF0
void bgs::protocol::channel::v2::server::MemberRemovedNotification::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.v2.server.MemberRemovedNotification)
  // optional .bgs.protocol.account.v1.GameAccountHandle agent_id = 1;
  if (has_agent_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->agent_id(), output);
  }

  // optional .bgs.protocol.channel.v2.ChannelId channel_id = 3;
  if (has_channel_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->channel_id(), output);
  }

  // optional uint32 reason = 4;
  if (has_reason()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->reason(), output);
  }

  // repeated .bgs.protocol.account.v1.GameAccountHandle member_id = 5;
  for (int i = 0; i < this->member_id_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->member_id(i), output);
  }

  // repeated uint64 member_account_id = 6;
  for (int i = 0; i < this->member_account_id_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      6, this->member_account_id(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.v2.server.MemberRemovedNotification)
}
