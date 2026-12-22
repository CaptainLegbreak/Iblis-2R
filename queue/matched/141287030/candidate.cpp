// bgs::protocol::authentication::v2::client::LogonRequest::SerializeWithCachedSizes, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141287030
void bgs::protocol::authentication::v2::client::LogonRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.authentication.v2.client.LogonRequest)
  // optional uint32 title_id = 1;
  if (has_title_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->title_id(), output);
  }

  // optional string platform = 2;
  if (has_platform()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->platform(), output);
  }

  // optional string locale = 3;
  if (has_locale()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->locale(), output);
  }

  // optional uint32 application_version = 4;
  if (has_application_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->application_version(), output);
  }

  // optional .bgs.protocol.authentication.v2.client.LogonOptions logon_options = 10;
  if (has_logon_options()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->logon_options(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.authentication.v2.client.LogonRequest)
}
