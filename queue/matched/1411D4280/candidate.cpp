// bgs::protocol::friends::v2::client::ReceivedInvitation::SerializeWithCachedSizes, as protoc wrote it in friends_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411D4280
void bgs::protocol::friends::v2::client::ReceivedInvitation::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.friends.v2.client.ReceivedInvitation)
  // optional uint64 id = 1;
  if (has_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->id(), output);
  }

  // optional .bgs.protocol.friends.v2.client.UserDescription inviter = 2;
  if (has_inviter()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->inviter(), output);
  }

  // optional .bgs.protocol.friends.v2.client.UserDescription invitee = 3 [deprecated = true];
  if (has_invitee()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->invitee(), output);
  }

  // optional uint32 level = 4;
  if (has_level()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->level(), output);
  }

  // optional fixed32 program = 5;
  if (has_program()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(5, this->program(), output);
  }

  // repeated .bgs.protocol.v2.Attribute attributes = 6;
  for (int i = 0; i < this->attributes_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->attributes(i), output);
  }

  // optional uint64 creation_time_s = 7;
  if (has_creation_time_s()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(7, this->creation_time_s(), output);
  }

  // optional uint64 expiration_time_s = 8;
  if (has_expiration_time_s()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(8, this->expiration_time_s(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.friends.v2.client.ReceivedInvitation)
}
