// bgs::protocol::session::v1::CreateSessionRequest::SerializeWithCachedSizesToArray, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Fixed32
#define IBLIS_KEPT_String
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/session_service.ltcg.h"

// 0x00000001411B83D0
::google::protobuf::uint8* bgs::protocol::session::v1::CreateSessionRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.session.v1.CreateSessionRequest)
  // optional .bgs.protocol.account.v1.Identity identity = 1;
  if (has_identity()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->identity(), target);
  }

  // optional fixed32 platform = 2;
  if (has_platform()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(2, this->platform(), target);
  }

  // optional fixed32 locale = 3;
  if (has_locale()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(3, this->locale(), target);
  }

  // optional string client_address = 4;
  if (has_client_address()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        4, this->client_address(), target);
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

  // optional bytes session_key = 7;
  if (has_session_key()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteBytesToArray(
        7, this->session_key(), target);
  }

  // optional .bgs.protocol.session.v1.SessionOptions options = 8;
  if (has_options()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        8, this->options(), target);
  }

  // optional bool requires_mark_alive = 9 [default = false];
  if (has_requires_mark_alive()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(9, this->requires_mark_alive(), target);
  }

  // optional string mac_address = 10;
  if (has_mac_address()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        10, this->mac_address(), target);
  }

  // optional string auth_platform = 11;
  if (has_auth_platform()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        11, this->auth_platform(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.session.v1.CreateSessionRequest)
  return target;
}
