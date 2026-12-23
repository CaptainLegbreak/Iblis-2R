// bgs::protocol::resources::v1::GetTitleIconsResponse::SerializeWithCachedSizesToArray, as protoc wrote it in resource_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/resource_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ContentHandle>(int field_number_arg, const ::bgs::protocol::ContentHandle& value, uint8* target);   // 0x0000000141228220

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// content_handle_types.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* bgs::protocol::TitleIconContentHandle::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.TitleIconContentHandle)
  // optional uint32 title_id = 1;
  if (has_title_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->title_id(), target);
  }

  // optional .bgs.protocol.ContentHandle content_handle = 2;
  if (has_content_handle()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->content_handle(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.TitleIconContentHandle)
  return target;
}

// 0x0000000141225050
::google::protobuf::uint8* bgs::protocol::resources::v1::GetTitleIconsResponse::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.resources.v1.GetTitleIconsResponse)
  // repeated .bgs.protocol.TitleIconContentHandle title_icon_content_handles = 1;
  for (int i = 0; i < this->title_icon_content_handles_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->title_icon_content_handles(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.resources.v1.GetTitleIconsResponse)
  return target;
}
