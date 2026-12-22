// bgs::protocol::channel::ChannelPrivilegeSet::ByteSize, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412379A0
int bgs::protocol::channel::ChannelPrivilegeSet::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool can_invite = 1;
    if (has_can_invite()) {
      total_size += 1 + 1;
    }

    // optional bool can_invite_with_reservation = 2;
    if (has_can_invite_with_reservation()) {
      total_size += 1 + 1;
    }

    // optional bool can_revoke_other_invitation = 3;
    if (has_can_revoke_other_invitation()) {
      total_size += 1 + 1;
    }

    // optional bool can_revoke_own_invitation = 4;
    if (has_can_revoke_own_invitation()) {
      total_size += 1 + 1;
    }

    // optional bool can_kick = 5;
    if (has_can_kick()) {
      total_size += 1 + 1;
    }

    // optional bool can_dissolve = 6;
    if (has_can_dissolve()) {
      total_size += 1 + 1;
    }

    // optional bool can_set_privacy = 7;
    if (has_can_set_privacy()) {
      total_size += 1 + 1;
    }

    // optional bool can_send_message = 8;
    if (has_can_send_message()) {
      total_size += 1 + 1;
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional bool can_receive_message = 9;
    if (has_can_receive_message()) {
      total_size += 1 + 1;
    }

    // optional bool can_set_attribute = 10;
    if (has_can_set_attribute()) {
      total_size += 1 + 1;
    }

    // optional bool can_set_other_member_attribute = 11;
    if (has_can_set_other_member_attribute()) {
      total_size += 1 + 1;
    }

    // optional bool can_set_own_member_attribute = 12;
    if (has_can_set_own_member_attribute()) {
      total_size += 1 + 1;
    }

    // optional bool can_enter_game = 13;
    if (has_can_enter_game()) {
      total_size += 1 + 1;
    }

    // optional bool can_suggest = 14;
    if (has_can_suggest()) {
      total_size += 1 + 1;
    }

    // optional bool can_approve = 15;
    if (has_can_approve()) {
      total_size += 1 + 1;
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
