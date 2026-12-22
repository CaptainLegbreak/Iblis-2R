// bgs::protocol::account::v1::AccountPrivacySetting::MergePartialFromCodedStream, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

// 0x000000014118AD40
bool bgs::protocol::account::v1::AccountPrivacySetting::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.account.v1.AccountPrivacySetting)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool is_using_rid = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_using_rid_)));
          set_has_is_using_rid();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_is_visible_for_view_friends;
        break;
      }

      // optional bool is_visible_for_view_friends = 2;
      case 2: {
        if (tag == 16) {
         parse_is_visible_for_view_friends:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_visible_for_view_friends_)));
          set_has_is_visible_for_view_friends();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_is_hidden_from_friend_finder;
        break;
      }

      // optional bool is_hidden_from_friend_finder = 3;
      case 3: {
        if (tag == 24) {
         parse_is_hidden_from_friend_finder:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_hidden_from_friend_finder_)));
          set_has_is_hidden_from_friend_finder();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_only_allow_friend_whispers;
        break;
      }

      // optional bool only_allow_friend_whispers = 4;
      case 4: {
        if (tag == 32) {
         parse_only_allow_friend_whispers:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &only_allow_friend_whispers_)));
          set_has_only_allow_friend_whispers();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.account.v1.AccountPrivacySetting)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.account.v1.AccountPrivacySetting)
  return false;
#undef DO_
}
