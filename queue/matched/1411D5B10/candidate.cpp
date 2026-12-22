// bgs::protocol::friends::v2::client::RemovedInvitationAssignment::SerializeWithCachedSizes, as protoc wrote it in friends_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411D5B10
void bgs::protocol::friends::v2::client::RemovedInvitationAssignment::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.friends.v2.client.RemovedInvitationAssignment)
  // optional uint64 invitation_id = 1;
  if (has_invitation_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->invitation_id(), output);
  }

  // optional uint32 reason = 2;
  if (has_reason()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->reason(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.friends.v2.client.RemovedInvitationAssignment)
}
