// bgs::protocol::channel::v2::GetChannelRequest::SerializeWithCachedSizes, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411E2500
void bgs::protocol::channel::v2::GetChannelRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.v2.GetChannelRequest)
  // optional .bgs.protocol.account.v1.GameAccountHandle agent_id = 1;
  if (has_agent_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->agent_id(), output);
  }

  // optional .bgs.protocol.channel.v2.ChannelId channel_id = 2;
  if (has_channel_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->channel_id(), output);
  }

  // optional bool fetch_attributes = 5;
  if (has_fetch_attributes()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->fetch_attributes(), output);
  }

  // optional bool fetch_members = 6;
  if (has_fetch_members()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->fetch_members(), output);
  }

  // optional bool fetch_invitations = 7;
  if (has_fetch_invitations()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->fetch_invitations(), output);
  }

  // optional bool fetch_roles = 8;
  if (has_fetch_roles()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(8, this->fetch_roles(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.v2.GetChannelRequest)
}
