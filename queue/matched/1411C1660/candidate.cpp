// bgs::protocol::session::v1::SessionQueueUpdatedNotification::SerializeWithCachedSizesToArray, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::Identity>(int field_number_arg, const ::bgs::protocol::account::v1::Identity& value, uint8* target);   // 0x00000001411C24E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411C1660
::google::protobuf::uint8* bgs::protocol::session::v1::SessionQueueUpdatedNotification::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.session.v1.SessionQueueUpdatedNotification)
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

  // optional uint32 position = 3;
  if (has_position()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->position(), target);
  }

  // optional uint64 avg_creation_time_ms = 4;
  if (has_avg_creation_time_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(4, this->avg_creation_time_ms(), target);
  }

  // optional uint64 queued_time_ms = 5;
  if (has_queued_time_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(5, this->queued_time_ms(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.session.v1.SessionQueueUpdatedNotification)
  return target;
}
