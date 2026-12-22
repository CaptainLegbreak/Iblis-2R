// bgs::protocol::session::v1::CreateSessionRequest::SerializeWithCachedSizes, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411B8150
void bgs::protocol::session::v1::CreateSessionRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v1.CreateSessionRequest)
  // optional .bgs.protocol.account.v1.Identity identity = 1;
  if (has_identity()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->identity(), output);
  }

  // optional fixed32 platform = 2;
  if (has_platform()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(2, this->platform(), output);
  }

  // optional fixed32 locale = 3;
  if (has_locale()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(3, this->locale(), output);
  }

  // optional string client_address = 4;
  if (has_client_address()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->client_address(), output);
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

  // optional bytes session_key = 7;
  if (has_session_key()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      7, this->session_key(), output);
  }

  // optional .bgs.protocol.session.v1.SessionOptions options = 8;
  if (has_options()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->options(), output);
  }

  // optional bool requires_mark_alive = 9 [default = false];
  if (has_requires_mark_alive()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(9, this->requires_mark_alive(), output);
  }

  // optional string mac_address = 10;
  if (has_mac_address()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      10, this->mac_address(), output);
  }

  // optional string auth_platform = 11;
  if (has_auth_platform()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      11, this->auth_platform(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v1.CreateSessionRequest)
}
