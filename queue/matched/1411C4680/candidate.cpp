// bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::MergePartialFromCodedStream, as protoc wrote it in game_utilities_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace v2 { class Variant; }}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::v2::Variant* RepeatedPtrField< ::bgs::protocol::v2::Variant>::Add();   // 0x00000001411C4D50
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/game_utilities_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::v2::Variant>(io::CodedInputStream* input_arg, ::bgs::protocol::v2::Variant* value);   // 0x00000001411C49E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411C4680
bool bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.game_utilities.v2.client.GetAllValuesForAttributeResponse)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .bgs.protocol.v2.Variant attribute_value = 1;
      case 1: {
        if (tag == 10) {
         parse_attribute_value:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_attribute_value()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_attribute_value;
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.game_utilities.v2.client.GetAllValuesForAttributeResponse)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.game_utilities.v2.client.GetAllValuesForAttributeResponse)
  return false;
#undef DO_
}
