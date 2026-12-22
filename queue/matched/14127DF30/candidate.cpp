// bgs::protocol::session::v2::client::RestoreOptions::SerializeWithCachedSizesToArray, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014127DF30
::google::protobuf::uint8* bgs::protocol::session::v2::client::RestoreOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.session.v2.client.RestoreOptions)
  // optional string client_address = 1;
  if (has_client_address()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->client_address(), target);
  }

  // optional string mac_address = 2;
  if (has_mac_address()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->mac_address(), target);
  }

  // optional string platform = 3;
  if (has_platform()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->platform(), target);
  }

  // optional string locale = 4;
  if (has_locale()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        4, this->locale(), target);
  }

  // optional int32 application_version = 5;
  if (has_application_version()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(5, this->application_version(), target);
  }

  // optional string user_agent = 6;
  if (has_user_agent()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        6, this->user_agent(), target);
  }

  // optional string auth_platform = 7;
  if (has_auth_platform()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        7, this->auth_platform(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.session.v2.client.RestoreOptions)
  return target;
}
