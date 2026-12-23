// bgs::protocol::session::v1::SessionGameTimeWarningNotification::SerializeWithCachedSizesToArray, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/session_service.ltcg.h"

// 0x00000001411C0C30
::google::protobuf::uint8* bgs::protocol::session::v1::SessionGameTimeWarningNotification::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.session.v1.SessionGameTimeWarningNotification)
  // optional .bgs.protocol.account.v1.Identity identity = 1;
  if (has_identity()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->identity(), target);
  }

  // optional string session_id = 2;
  if (has_session_id()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->session_id(), target);
  }

  // optional uint32 remaining_time_duration_min = 3;
  if (has_remaining_time_duration_min()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->remaining_time_duration_min(), target);
  }

  // optional uint32 restriction_type = 4;
  if (has_restriction_type()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(4, this->restriction_type(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.session.v1.SessionGameTimeWarningNotification)
  return target;
}
