// bgs::protocol::authentication::v2::client::LogonOptions::SerializeWithCachedSizes, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141289400
void bgs::protocol::authentication::v2::client::LogonOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.authentication.v2.client.LogonOptions)
  // optional bytes auth_token = 1;
  if (has_auth_token()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      1, this->auth_token(), output);
  }

  // optional string user_agent = 2;
  if (has_user_agent()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->user_agent(), output);
  }

  // optional string device_id = 3;
  if (has_device_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->device_id(), output);
  }

  // optional string email = 10;
  if (has_email()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      10, this->email(), output);
  }

  // optional string phone_number = 11;
  if (has_phone_number()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      11, this->phone_number(), output);
  }

  // optional string auth_platform = 12;
  if (has_auth_platform()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      12, this->auth_platform(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.authentication.v2.client.LogonOptions)
}
