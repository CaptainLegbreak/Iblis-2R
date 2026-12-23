// bgs::protocol::SemanticVersion::SerializeWithCachedSizesToArray, as protoc wrote it in semantic_version.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x0000000141209470
::google::protobuf::uint8* bgs::protocol::SemanticVersion::SerializeWithCachedSizesToArray(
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
