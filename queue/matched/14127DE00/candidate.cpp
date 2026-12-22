// bgs::protocol::session::v2::client::RestoreOptions::SerializeWithCachedSizes, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014127DE00
void bgs::protocol::session::v2::client::RestoreOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v2.client.RestoreOptions)
  // optional string client_address = 1;
  if (has_client_address()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->client_address(), output);
  }

  // optional string mac_address = 2;
  if (has_mac_address()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->mac_address(), output);
  }

  // optional string platform = 3;
  if (has_platform()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->platform(), output);
  }

  // optional string locale = 4;
  if (has_locale()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->locale(), output);
  }

  // optional int32 application_version = 5;
  if (has_application_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(5, this->application_version(), output);
  }

  // optional string user_agent = 6;
  if (has_user_agent()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      6, this->user_agent(), output);
  }

  // optional string auth_platform = 7;
  if (has_auth_platform()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      7, this->auth_platform(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v2.client.RestoreOptions)
}
