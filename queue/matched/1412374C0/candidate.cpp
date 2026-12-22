// bgs::protocol::channel::ChannelPrivilegeSet::SerializeWithCachedSizes, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412374C0
void bgs::protocol::channel::ChannelPrivilegeSet::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.ChannelPrivilegeSet)
  // optional bool can_invite = 1;
  if (has_can_invite()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(1, this->can_invite(), output);
  }

  // optional bool can_invite_with_reservation = 2;
  if (has_can_invite_with_reservation()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->can_invite_with_reservation(), output);
  }

  // optional bool can_revoke_other_invitation = 3;
  if (has_can_revoke_other_invitation()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->can_revoke_other_invitation(), output);
  }

  // optional bool can_revoke_own_invitation = 4;
  if (has_can_revoke_own_invitation()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->can_revoke_own_invitation(), output);
  }

  // optional bool can_kick = 5;
  if (has_can_kick()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->can_kick(), output);
  }

  // optional bool can_dissolve = 6;
  if (has_can_dissolve()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->can_dissolve(), output);
  }

  // optional bool can_set_privacy = 7;
  if (has_can_set_privacy()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->can_set_privacy(), output);
  }

  // optional bool can_send_message = 8;
  if (has_can_send_message()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(8, this->can_send_message(), output);
  }

  // optional bool can_receive_message = 9;
  if (has_can_receive_message()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(9, this->can_receive_message(), output);
  }

  // optional bool can_set_attribute = 10;
  if (has_can_set_attribute()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(10, this->can_set_attribute(), output);
  }

  // optional bool can_set_other_member_attribute = 11;
  if (has_can_set_other_member_attribute()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(11, this->can_set_other_member_attribute(), output);
  }

  // optional bool can_set_own_member_attribute = 12;
  if (has_can_set_own_member_attribute()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(12, this->can_set_own_member_attribute(), output);
  }

  // optional bool can_enter_game = 13;
  if (has_can_enter_game()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(13, this->can_enter_game(), output);
  }

  // optional bool can_suggest = 14;
  if (has_can_suggest()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(14, this->can_suggest(), output);
  }

  // optional bool can_approve = 15;
  if (has_can_approve()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(15, this->can_approve(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.ChannelPrivilegeSet)
}
