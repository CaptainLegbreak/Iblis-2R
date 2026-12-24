// bgs::protocol::whisper::v1::SendWhisperRequest::MergePartialFromCodedStream, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_POP_LIMIT __forceinline
#define IBLIS_KEPT_SendWhisperRequest_agent_id
#define IBLIS_KEPT_SendWhisperRequest_whisper
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountId>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountId* value);   // 0x000000014118E2B0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000141259DB0
bool bgs::protocol::whisper::v1::SendWhisperRequest::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.whisper.v1.SendWhisperRequest)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.account.v1.AccountId agent_id = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_agent_id()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_whisper;
        break;
      }

      // optional .bgs.protocol.whisper.v1.SendOptions whisper = 2;
      case 2: {
        if (tag == 18) {
         parse_whisper:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_whisper()));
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.whisper.v1.SendWhisperRequest)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.whisper.v1.SendWhisperRequest)
  return false;
#undef DO_
}
