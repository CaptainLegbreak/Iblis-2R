// bgs::protocol::authentication::v2::client::LogonOptions::SerializeWithCachedSizesToArray, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/authentication_types.ltcg.h"

// 0x00000001412894D0
::google::protobuf::uint8* bgs::protocol::authentication::v2::client::LogonOptions::SerializeWithCachedSizesToArray(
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
