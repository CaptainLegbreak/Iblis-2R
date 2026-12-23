// bgs::protocol::friends::v2::client::AcceptInvitationRequest::SerializeWithCachedSizesToArray, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/friends_service.ltcg.h"

// friends_types.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* bgs::protocol::friends::v2::client::AcceptInvitationOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.friends.v2.client.AcceptInvitationOptions)
  // optional uint32 level = 1;
  if (has_level()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->level(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.friends.v2.client.AcceptInvitationOptions)
  return target;
}

// 0x0000000141241EA0
::google::protobuf::uint8* bgs::protocol::friends::v2::client::AcceptInvitationRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.friends.v2.client.AcceptInvitationRequest)
  // optional uint64 invitation_id = 1;
  if (has_invitation_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->invitation_id(), target);
  }

  // optional .bgs.protocol.friends.v2.client.AcceptInvitationOptions options = 2;
  if (has_options()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->options(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.friends.v2.client.AcceptInvitationRequest)
  return target;
}
