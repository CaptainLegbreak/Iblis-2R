// bgs::protocol::authentication::v1::VersionInfo::SerializeWithCachedSizes, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411CE150
void bgs::protocol::authentication::v1::VersionInfo::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.authentication.v1.VersionInfo)
  // optional uint32 number = 1;
  if (has_number()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->number(), output);
  }

  // optional string patch = 2;
  if (has_patch()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->patch(), output);
  }

  // optional bool is_optional = 3;
  if (has_is_optional()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->is_optional(), output);
  }

  // optional uint64 kick_time = 4;
  if (has_kick_time()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(4, this->kick_time(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.authentication.v1.VersionInfo)
}
