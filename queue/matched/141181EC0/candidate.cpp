// bgs::protocol::account::v1::GameTimeRemainingInfo::MergePartialFromCodedStream, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

// 0x0000000141181EC0
bool bgs::protocol::account::v1::GameTimeRemainingInfo::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.account.v1.GameTimeRemainingInfo)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 minutes_remaining = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &minutes_remaining_)));
          set_has_minutes_remaining();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_parental_daily_minutes_remaining;
        break;
      }

      // optional uint32 parental_daily_minutes_remaining = 2;
      case 2: {
        if (tag == 16) {
         parse_parental_daily_minutes_remaining:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &parental_daily_minutes_remaining_)));
          set_has_parental_daily_minutes_remaining();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_parental_weekly_minutes_remaining;
        break;
      }

      // optional uint32 parental_weekly_minutes_remaining = 3;
      case 3: {
        if (tag == 24) {
         parse_parental_weekly_minutes_remaining:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &parental_weekly_minutes_remaining_)));
          set_has_parental_weekly_minutes_remaining();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_seconds_remaining_until_kick;
        break;
      }

      // optional uint32 seconds_remaining_until_kick = 4 [deprecated = true];
      case 4: {
        if (tag == 32) {
         parse_seconds_remaining_until_kick:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &seconds_remaining_until_kick_)));
          set_has_seconds_remaining_until_kick();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.account.v1.GameTimeRemainingInfo)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.account.v1.GameTimeRemainingInfo)
  return false;
#undef DO_
}
