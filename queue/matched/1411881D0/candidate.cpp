// bgs::protocol::account::v1::GameAccountState::MergePartialFromCodedStream, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_POP_LIMIT __forceinline
#define IBLIS_KEPT_GameAccountState_game_level_info
#define IBLIS_KEPT_GameAccountState_game_time_info
#define IBLIS_KEPT_GameAccountState_game_status
#define IBLIS_KEPT_GameAccountState_raf_info
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameLevelInfo>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameLevelInfo* value);   // 0x00000001411907F0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameStatus>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameStatus* value);   // 0x0000000141190910
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::RAFInfo>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::RAFInfo* value);   // 0x00000001411912B0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411881D0
bool bgs::protocol::account::v1::GameAccountState::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.account.v1.GameAccountState)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.account.v1.GameLevelInfo game_level_info = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_game_level_info()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_game_time_info;
        break;
      }

      // optional .bgs.protocol.account.v1.GameTimeInfo game_time_info = 2;
      case 2: {
        if (tag == 18) {
         parse_game_time_info:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_game_time_info()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_game_status;
        break;
      }

      // optional .bgs.protocol.account.v1.GameStatus game_status = 3;
      case 3: {
        if (tag == 26) {
         parse_game_status:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_game_status()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_raf_info;
        break;
      }

      // optional .bgs.protocol.account.v1.RAFInfo raf_info = 4;
      case 4: {
        if (tag == 34) {
         parse_raf_info:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_raf_info()));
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.account.v1.GameAccountState)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.account.v1.GameAccountState)
  return false;
#undef DO_
}
