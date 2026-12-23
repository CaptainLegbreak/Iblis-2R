// bgs::protocol::channel::ChannelPrivilegeSet::MergePartialFromCodedStream, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/channel_role_set.ltcg.h"

// 0x0000000141236D50
bool bgs::protocol::channel::ChannelPrivilegeSet::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.channel.ChannelPrivilegeSet)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool can_invite = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_invite_)));
          set_has_can_invite();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_can_invite_with_reservation;
        break;
      }

      // optional bool can_invite_with_reservation = 2;
      case 2: {
        if (tag == 16) {
         parse_can_invite_with_reservation:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_invite_with_reservation_)));
          set_has_can_invite_with_reservation();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_can_revoke_other_invitation;
        break;
      }

      // optional bool can_revoke_other_invitation = 3;
      case 3: {
        if (tag == 24) {
         parse_can_revoke_other_invitation:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_revoke_other_invitation_)));
          set_has_can_revoke_other_invitation();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_can_revoke_own_invitation;
        break;
      }

      // optional bool can_revoke_own_invitation = 4;
      case 4: {
        if (tag == 32) {
         parse_can_revoke_own_invitation:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_revoke_own_invitation_)));
          set_has_can_revoke_own_invitation();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_can_kick;
        break;
      }

      // optional bool can_kick = 5;
      case 5: {
        if (tag == 40) {
         parse_can_kick:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_kick_)));
          set_has_can_kick();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_can_dissolve;
        break;
      }

      // optional bool can_dissolve = 6;
      case 6: {
        if (tag == 48) {
         parse_can_dissolve:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_dissolve_)));
          set_has_can_dissolve();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_can_set_privacy;
        break;
      }

      // optional bool can_set_privacy = 7;
      case 7: {
        if (tag == 56) {
         parse_can_set_privacy:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_set_privacy_)));
          set_has_can_set_privacy();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_can_send_message;
        break;
      }

      // optional bool can_send_message = 8;
      case 8: {
        if (tag == 64) {
         parse_can_send_message:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_send_message_)));
          set_has_can_send_message();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_can_receive_message;
        break;
      }

      // optional bool can_receive_message = 9;
      case 9: {
        if (tag == 72) {
         parse_can_receive_message:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_receive_message_)));
          set_has_can_receive_message();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_can_set_attribute;
        break;
      }

      // optional bool can_set_attribute = 10;
      case 10: {
        if (tag == 80) {
         parse_can_set_attribute:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_set_attribute_)));
          set_has_can_set_attribute();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(88)) goto parse_can_set_other_member_attribute;
        break;
      }

      // optional bool can_set_other_member_attribute = 11;
      case 11: {
        if (tag == 88) {
         parse_can_set_other_member_attribute:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_set_other_member_attribute_)));
          set_has_can_set_other_member_attribute();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(96)) goto parse_can_set_own_member_attribute;
        break;
      }

      // optional bool can_set_own_member_attribute = 12;
      case 12: {
        if (tag == 96) {
         parse_can_set_own_member_attribute:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_set_own_member_attribute_)));
          set_has_can_set_own_member_attribute();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(104)) goto parse_can_enter_game;
        break;
      }

      // optional bool can_enter_game = 13;
      case 13: {
        if (tag == 104) {
         parse_can_enter_game:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_enter_game_)));
          set_has_can_enter_game();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(112)) goto parse_can_suggest;
        break;
      }

      // optional bool can_suggest = 14;
      case 14: {
        if (tag == 112) {
         parse_can_suggest:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_suggest_)));
          set_has_can_suggest();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(120)) goto parse_can_approve;
        break;
      }

      // optional bool can_approve = 15;
      case 15: {
        if (tag == 120) {
         parse_can_approve:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &can_approve_)));
          set_has_can_approve();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, mutable_unknown_fields()));
        break;
      }
    }
  }
success:
  // @@protoc_insertion_point(parse_success:bgs.protocol.channel.ChannelPrivilegeSet)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.channel.ChannelPrivilegeSet)
  return false;
#undef DO_
}
