// bgs::protocol::account::v1::GameTimeInfo::MergePartialFromCodedStream, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

// 0x00000001411817F0
bool bgs::protocol::account::v1::GameTimeInfo::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.account.v1.GameTimeInfo)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool is_unlimited_play_time = 3;
      case 3: {
        if (tag == 24) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_unlimited_play_time_)));
          set_has_is_unlimited_play_time();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_play_time_expires;
        break;
      }

      // optional uint64 play_time_expires = 5;
      case 5: {
        if (tag == 40) {
         parse_play_time_expires:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &play_time_expires_)));
          set_has_play_time_expires();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_is_subscription;
        break;
      }

      // optional bool is_subscription = 6;
      case 6: {
        if (tag == 48) {
         parse_is_subscription:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_subscription_)));
          set_has_is_subscription();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_is_recurring_subscription;
        break;
      }

      // optional bool is_recurring_subscription = 7;
      case 7: {
        if (tag == 56) {
         parse_is_recurring_subscription:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_recurring_subscription_)));
          set_has_is_recurring_subscription();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.account.v1.GameTimeInfo)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.account.v1.GameTimeInfo)
  return false;
#undef DO_
}
