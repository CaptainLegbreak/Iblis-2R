// bgs::protocol::friends::v2::client::UpdateFriendStateRequest::SerializeWithCachedSizes, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141242E00
void bgs::protocol::friends::v2::client::UpdateFriendStateRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.friends.v2.client.UpdateFriendStateRequest)
  // optional uint64 target_account_id = 1;
  if (has_target_account_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->target_account_id(), output);
  }

  // optional .bgs.protocol.friends.v2.client.UpdateFriendStateOptions options = 2;
  if (has_options()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->options(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.friends.v2.client.UpdateFriendStateRequest)
}
