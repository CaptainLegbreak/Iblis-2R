// bgs::protocol::friends::v2::client::SendInvitationTarget::SerializeWithCachedSizes, as protoc wrote it in friends_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411D1BC0
void bgs::protocol::friends::v2::client::SendInvitationTarget::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.friends.v2.client.SendInvitationTarget)
  // optional string name = 1;
  if (has_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->name(), output);
  }

  // optional uint64 account_id = 10;
  if (has_account_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(10, this->account_id(), output);
  }

  // optional string email = 11;
  if (has_email()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      11, this->email(), output);
  }

  // optional string battle_tag = 12;
  if (has_battle_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      12, this->battle_tag(), output);
  }

  // optional string phone_number = 13;
  if (has_phone_number()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      13, this->phone_number(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.friends.v2.client.SendInvitationTarget)
}
