// bgs::protocol::profanity::v1::WordFilters::MergePartialFromCodedStream, as protoc wrote it in profanity_filter_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace profanity { namespace v1 { class WordFilter; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::profanity::v1::WordFilter* RepeatedPtrField< ::bgs::protocol::profanity::v1::WordFilter>::Add();   // 0x0000000141284170
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/profanity_filter_config.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/profanity_filter_config.ltcg.h"

// 0x0000000141283B80
bool bgs::protocol::profanity::v1::WordFilters::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.profanity.v1.WordFilters)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .bgs.protocol.profanity.v1.WordFilter filters = 1;
      case 1: {
        if (tag == 10) {
         parse_filters:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_filters()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_filters;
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.profanity.v1.WordFilters)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.profanity.v1.WordFilters)
  return false;
#undef DO_
}
