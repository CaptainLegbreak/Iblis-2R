// bgs::protocol::channel::v2::UpdateMemberStateOptions::SerializeWithCachedSizes, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412BBF30
void bgs::protocol::channel::v2::UpdateMemberStateOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.v2.UpdateMemberStateOptions)
  // optional .bgs.protocol.account.v1.GameAccountHandle member_id = 1;
  if (has_member_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->member_id(), output);
  }

  // repeated .bgs.protocol.v2.Attribute attribute = 2;
  for (int i = 0; i < this->attribute_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->attribute(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.v2.UpdateMemberStateOptions)
}
