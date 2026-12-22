// bgs::protocol::SemanticVersion::SerializeWithCachedSizes, as protoc wrote it in semantic_version.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/semantic_version.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412093A0
void bgs::protocol::SemanticVersion::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.SemanticVersion)
  // optional uint32 major_version = 1;
  if (has_major_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->major_version(), output);
  }

  // optional uint32 minor_version = 2;
  if (has_minor_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->minor_version(), output);
  }

  // optional uint32 patch_version = 3;
  if (has_patch_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->patch_version(), output);
  }

  // optional string version_string = 4;
  if (has_version_string()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->version_string(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.SemanticVersion)
}
