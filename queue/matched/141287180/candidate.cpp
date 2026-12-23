// bgs::protocol::authentication::v2::client::LogonRequest::SerializeWithCachedSizesToArray, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/authentication_service.ltcg.h"

// authentication_types.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* bgs::protocol::authentication::v2::client::LogonOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.authentication.v2.client.LogonOptions)
  // optional bytes auth_token = 1;
  if (has_auth_token()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteBytesToArray(
        1, this->auth_token(), target);
  }

  // optional string user_agent = 2;
  if (has_user_agent()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->user_agent(), target);
  }

  // optional string device_id = 3;
  if (has_device_id()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->device_id(), target);
  }

  // optional string email = 10;
  if (has_email()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        10, this->email(), target);
  }

  // optional string phone_number = 11;
  if (has_phone_number()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        11, this->phone_number(), target);
  }

  // optional string auth_platform = 12;
  if (has_auth_platform()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        12, this->auth_platform(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.authentication.v2.client.LogonOptions)
  return target;
}

// 0x0000000141287180
::google::protobuf::uint8* bgs::protocol::authentication::v2::client::LogonRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.authentication.v2.client.LogonRequest)
  // optional uint32 title_id = 1;
  if (has_title_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->title_id(), target);
  }

  // optional string platform = 2;
  if (has_platform()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->platform(), target);
  }

  // optional string locale = 3;
  if (has_locale()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->locale(), target);
  }

  // optional uint32 application_version = 4;
  if (has_application_version()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(4, this->application_version(), target);
  }

  // optional .bgs.protocol.authentication.v2.client.LogonOptions logon_options = 10;
  if (has_logon_options()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        10, this->logon_options(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.authentication.v2.client.LogonRequest)
  return target;
}
