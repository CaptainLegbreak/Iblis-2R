// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::ContentHandle>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Fixed32
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/content_handle_types.ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::ContentHandle::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.ContentHandle)
  // required fixed32 region = 1;
  if (has_region()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(1, this->region(), target);
  }

  // required fixed32 usage = 2;
  if (has_usage()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(2, this->usage(), target);
  }

  // required bytes hash = 3;
  if (has_hash()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteBytesToArray(
        3, this->hash(), target);
  }

  // optional string proto_url = 4;
  if (has_proto_url()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        4, this->proto_url(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.ContentHandle)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001411A39B0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ContentHandle>(
    int field_number, const ::bgs::protocol::ContentHandle& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::ContentHandle::GetCachedSize(), target);
  return value.::bgs::protocol::ContentHandle
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
