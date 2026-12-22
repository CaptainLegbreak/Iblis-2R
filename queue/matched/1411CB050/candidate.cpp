// bgs::protocol::authentication::v1::LogonRequest::SerializeWithCachedSizes, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411CB050
void bgs::protocol::authentication::v1::LogonRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.authentication.v1.LogonRequest)
  // optional string program = 1;
  if (has_program()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->program(), output);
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

  // optional string email = 4;
  if (has_email()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->email(), output);
  }

  // optional string version = 5;
  if (has_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->version(), output);
  }

  // optional int32 application_version = 6;
  if (has_application_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(6, this->application_version(), output);
  }

  // optional bool public_computer = 7;
  if (has_public_computer()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->public_computer(), output);
  }

  // optional bool allow_logon_queue_notifications = 10 [default = false];
  if (has_allow_logon_queue_notifications()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(10, this->allow_logon_queue_notifications(), output);
  }

  // optional bytes cached_web_credentials = 12;
  if (has_cached_web_credentials()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      12, this->cached_web_credentials(), output);
  }

  // optional string user_agent = 14;
  if (has_user_agent()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      14, this->user_agent(), output);
  }

  // optional string device_id = 15;
  if (has_device_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      15, this->device_id(), output);
  }

  // optional string phone_number = 16;
  if (has_phone_number()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      16, this->phone_number(), output);
  }

  // optional string auth_platform = 17;
  if (has_auth_platform()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      17, this->auth_platform(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.authentication.v1.LogonRequest)
}
