// bgs::protocol::friends::v2::client::GetFriendsRequest::SerializeWithCachedSizes, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014123EB70
void bgs::protocol::friends::v2::client::GetFriendsRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.friends.v2.client.GetFriendsRequest)
  // optional .bgs.protocol.friends.v2.client.GetFriendsOptions options = 1;
  if (has_options()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->options(), output);
  }

  // optional uint64 continuation = 2;
  if (has_continuation()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(2, this->continuation(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.friends.v2.client.GetFriendsRequest)
}
