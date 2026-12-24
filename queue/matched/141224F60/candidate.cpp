// bgs::protocol::resources::v1::GetTitleIconsResponse::MergePartialFromCodedStream, as protoc wrote it in resource_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { class TitleIconContentHandle; }}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::TitleIconContentHandle* RepeatedPtrField< ::bgs::protocol::TitleIconContentHandle>::Add();   // 0x0000000141225640
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/resource_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::TitleIconContentHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::TitleIconContentHandle* value);   // 0x0000000141225430

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000141224F60
bool bgs::protocol::resources::v1::GetTitleIconsResponse::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.resources.v1.GetTitleIconsResponse)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .bgs.protocol.TitleIconContentHandle title_icon_content_handles = 1;
      case 1: {
        if (tag == 10) {
         parse_title_icon_content_handles:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_title_icon_content_handles()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_title_icon_content_handles;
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.resources.v1.GetTitleIconsResponse)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.resources.v1.GetTitleIconsResponse)
  return false;
#undef DO_
}
