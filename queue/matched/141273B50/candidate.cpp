// bgs::protocol::connection::v1::ClientSdkVersionInfo::SerializeWithCachedSizes, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141273B50
void bgs::protocol::connection::v1::ClientSdkVersionInfo::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.connection.v1.ClientSdkVersionInfo)
  // optional string sdk_name = 1;
  if (has_sdk_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->sdk_name(), output);
  }

  // optional .bgs.protocol.SemanticVersion sdk_version = 2;
  if (has_sdk_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->sdk_version(), output);
  }

  // optional .bgs.protocol.SemanticVersion protocol_version = 3;
  if (has_protocol_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->protocol_version(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.connection.v1.ClientSdkVersionInfo)
}
