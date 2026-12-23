// bgs::protocol::friends::v2::client::SendInvitationTarget::SerializeWithCachedSizesToArray, as protoc wrote it in friends_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/friends_types.ltcg.h"

// 0x00000001411D1C90
::google::protobuf::uint8* bgs::protocol::friends::v2::client::SendInvitationTarget::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.friends.v2.client.SendInvitationTarget)
  // optional string name = 1;
  if (has_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->name(), target);
  }

  // optional uint64 account_id = 10;
  if (has_account_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(10, this->account_id(), target);
  }

  // optional string email = 11;
  if (has_email()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        11, this->email(), target);
  }

  // optional string battle_tag = 12;
  if (has_battle_tag()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        12, this->battle_tag(), target);
  }

  // optional string phone_number = 13;
  if (has_phone_number()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        13, this->phone_number(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.friends.v2.client.SendInvitationTarget)
  return target;
}
