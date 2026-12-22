// bgs::protocol::account::v1::GameAccountFieldTags::MergePartialFromCodedStream, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

// 0x0000000141179880
bool bgs::protocol::account::v1::GameAccountFieldTags::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.account.v1.GameAccountFieldTags)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional fixed32 game_level_info_tag = 2;
      case 2: {
        if (tag == 21) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_FIXED32>(
                 input, &game_level_info_tag_)));
          set_has_game_level_info_tag();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(29)) goto parse_game_time_info_tag;
        break;
      }

      // optional fixed32 game_time_info_tag = 3;
      case 3: {
        if (tag == 29) {
         parse_game_time_info_tag:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_FIXED32>(
                 input, &game_time_info_tag_)));
          set_has_game_time_info_tag();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(37)) goto parse_game_status_tag;
        break;
      }

      // optional fixed32 game_status_tag = 4;
      case 4: {
        if (tag == 37) {
         parse_game_status_tag:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_FIXED32>(
                 input, &game_status_tag_)));
          set_has_game_status_tag();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(45)) goto parse_raf_info_tag;
        break;
      }

      // optional fixed32 raf_info_tag = 5;
      case 5: {
        if (tag == 45) {
         parse_raf_info_tag:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_FIXED32>(
                 input, &raf_info_tag_)));
          set_has_raf_info_tag();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.account.v1.GameAccountFieldTags)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.account.v1.GameAccountFieldTags)
  return false;
#undef DO_
}
