// bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::MergePartialFromCodedStream, as protoc wrote it in recent_players_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace recent_players { namespace v1 { namespace client { class RecentPlayerOptions; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::recent_players::v1::client::RecentPlayerOptions* RepeatedPtrField< ::bgs::protocol::recent_players::v1::client::RecentPlayerOptions>::Add();   // 0x0000000140C57F30
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v1/recent_players_types.ltcg.h"

// 0x00000001411D9A40
bool bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.recent_players.v1.client.AddRecentPlayersOptions)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .bgs.protocol.recent_players.v1.client.RecentPlayerOptions recent_player = 2;
      case 2: {
        if (tag == 18) {
         parse_recent_player:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_recent_player()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_recent_player;
        if (input->ExpectTag(29)) goto parse_program;
        break;
      }

      // optional fixed32 program = 3;
      case 3: {
        if (tag == 29) {
         parse_program:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_FIXED32>(
                 input, &program_)));
          set_has_program();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.recent_players.v1.client.AddRecentPlayersOptions)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.recent_players.v1.client.AddRecentPlayersOptions)
  return false;
#undef DO_
}
