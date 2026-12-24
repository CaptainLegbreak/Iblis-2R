// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::SemanticVersion>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/semantic_version.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/semantic_version.ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::SemanticVersion::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.SemanticVersion)
  // optional uint32 major_version = 1;
  if (has_major_version()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->major_version(), target);
  }

  // optional uint32 minor_version = 2;
  if (has_minor_version()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(2, this->minor_version(), target);
  }

  // optional uint32 patch_version = 3;
  if (has_patch_version()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->patch_version(), target);
  }

  // optional string version_string = 4;
  if (has_version_string()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        4, this->version_string(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.SemanticVersion)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001412796D0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::SemanticVersion>(
    int field_number, const ::bgs::protocol::SemanticVersion& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::SemanticVersion::GetCachedSize(), target);
  return value.::bgs::protocol::SemanticVersion
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
