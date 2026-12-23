// bgs::protocol::authentication::v1::LogonRequest::SerializeWithCachedSizesToArray, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/authentication_service.ltcg.h"

// 0x00000001411CB250
::google::protobuf::uint8* bgs::protocol::authentication::v1::LogonRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.authentication.v1.LogonRequest)
  // optional string program = 1;
  if (has_program()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        1, this->program(), target);
  }

  // optional string platform = 2;
  if (has_platform()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        2, this->platform(), target);
  }

  // optional string locale = 3;
  if (has_locale()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        3, this->locale(), target);
  }

  // optional string email = 4;
  if (has_email()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        4, this->email(), target);
  }

  // optional string version = 5;
  if (has_version()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        5, this->version(), target);
  }

  // optional int32 application_version = 6;
  if (has_application_version()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(6, this->application_version(), target);
  }

  // optional bool public_computer = 7;
  if (has_public_computer()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->public_computer(), target);
  }

  // optional bool allow_logon_queue_notifications = 10 [default = false];
  if (has_allow_logon_queue_notifications()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(10, this->allow_logon_queue_notifications(), target);
  }

  // optional bytes cached_web_credentials = 12;
  if (has_cached_web_credentials()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        12, this->cached_web_credentials(), target);
  }

  // optional string user_agent = 14;
  if (has_user_agent()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        14, this->user_agent(), target);
  }

  // optional string device_id = 15;
  if (has_device_id()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        15, this->device_id(), target);
  }

  // optional string phone_number = 16;
  if (has_phone_number()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        16, this->phone_number(), target);
  }

  // optional string auth_platform = 17;
  if (has_auth_platform()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        17, this->auth_platform(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.authentication.v1.LogonRequest)
  return target;
}
