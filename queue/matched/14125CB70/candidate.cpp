// bgs::protocol::whisper::v1::GetWhisperMessagesResponse::MergePartialFromCodedStream, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace whisper { namespace v1 { class Whisper; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::whisper::v1::Whisper* RepeatedPtrField< ::bgs::protocol::whisper::v1::Whisper>::Add();   // 0x0000000141122570
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::whisper::v1::Whisper>(io::CodedInputStream* input_arg, ::bgs::protocol::whisper::v1::Whisper* value);   // 0x0000000141202340

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x000000014125CB70
bool bgs::protocol::whisper::v1::GetWhisperMessagesResponse::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.whisper.v1.GetWhisperMessagesResponse)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .bgs.protocol.whisper.v1.Whisper whisper = 1;
      case 1: {
        if (tag == 10) {
         parse_whisper:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_whisper()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_whisper;
        if (input->ExpectTag(16)) goto parse_continuation;
        break;
      }

      // optional uint64 continuation = 2;
      case 2: {
        if (tag == 16) {
         parse_continuation:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &continuation_)));
          set_has_continuation();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.whisper.v1.GetWhisperMessagesResponse)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.whisper.v1.GetWhisperMessagesResponse)
  return false;
#undef DO_
}
