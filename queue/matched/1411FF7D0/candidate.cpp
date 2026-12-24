// bgs::protocol::whisper::v1::WhisperNotification::MergePartialFromCodedStream, as protoc wrote it in whisper_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_KEPT_WhisperNotification_subscriber_id
#define IBLIS_KEPT_WhisperNotification_whisper
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/whisper_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountId>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountId* value);   // 0x000000014118E2B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::whisper::v1::Whisper>(io::CodedInputStream* input_arg, ::bgs::protocol::whisper::v1::Whisper* value);   // 0x0000000141202340

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411FF7D0
bool bgs::protocol::whisper::v1::WhisperNotification::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.whisper.v1.WhisperNotification)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.account.v1.AccountId subscriber_id = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_subscriber_id()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_whisper;
        break;
      }

      // optional .bgs.protocol.whisper.v1.Whisper whisper = 2;
      case 2: {
        if (tag == 18) {
         parse_whisper:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_whisper()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_sender_battle_tag;
        break;
      }

      // optional string sender_battle_tag = 3;
      case 3: {
        if (tag == 26) {
         parse_sender_battle_tag:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_sender_battle_tag()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->sender_battle_tag(), ::google::protobuf::internal::WireFormat::PARSE, "sender_battle_tag"));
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.whisper.v1.WhisperNotification)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.whisper.v1.WhisperNotification)
  return false;
#undef DO_
}
