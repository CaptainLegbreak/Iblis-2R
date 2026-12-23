// bgs::protocol::channel::ChannelPrivilegeSet::SerializeWithCachedSizesToArray, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/channel_role_set.ltcg.h"

// 0x00000001412377A0
::google::protobuf::uint8* bgs::protocol::channel::ChannelPrivilegeSet::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.ChannelPrivilegeSet)
  // optional bool can_invite = 1;
  if (has_can_invite()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(1, this->can_invite(), target);
  }

  // optional bool can_invite_with_reservation = 2;
  if (has_can_invite_with_reservation()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(2, this->can_invite_with_reservation(), target);
  }

  // optional bool can_revoke_other_invitation = 3;
  if (has_can_revoke_other_invitation()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->can_revoke_other_invitation(), target);
  }

  // optional bool can_revoke_own_invitation = 4;
  if (has_can_revoke_own_invitation()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->can_revoke_own_invitation(), target);
  }

  // optional bool can_kick = 5;
  if (has_can_kick()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->can_kick(), target);
  }

  // optional bool can_dissolve = 6;
  if (has_can_dissolve()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->can_dissolve(), target);
  }

  // optional bool can_set_privacy = 7;
  if (has_can_set_privacy()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->can_set_privacy(), target);
  }

  // optional bool can_send_message = 8;
  if (has_can_send_message()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(8, this->can_send_message(), target);
  }

  // optional bool can_receive_message = 9;
  if (has_can_receive_message()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(9, this->can_receive_message(), target);
  }

  // optional bool can_set_attribute = 10;
  if (has_can_set_attribute()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(10, this->can_set_attribute(), target);
  }

  // optional bool can_set_other_member_attribute = 11;
  if (has_can_set_other_member_attribute()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(11, this->can_set_other_member_attribute(), target);
  }

  // optional bool can_set_own_member_attribute = 12;
  if (has_can_set_own_member_attribute()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(12, this->can_set_own_member_attribute(), target);
  }

  // optional bool can_enter_game = 13;
  if (has_can_enter_game()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(13, this->can_enter_game(), target);
  }

  // optional bool can_suggest = 14;
  if (has_can_suggest()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(14, this->can_suggest(), target);
  }

  // optional bool can_approve = 15;
  if (has_can_approve()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(15, this->can_approve(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.ChannelPrivilegeSet)
  return target;
}
