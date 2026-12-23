// bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification::SerializeWithCachedSizesToArray, as protoc wrote it in authentication_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/authentication_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/authentication_listener.ltcg.h"

// authentication_types.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* bgs::protocol::authentication::v2::client::LogonQueueState::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.authentication.v2.client.LogonQueueState)
  // optional uint32 position = 1;
  if (has_position()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->position(), target);
  }

  // optional uint64 estimated_queue_exit_time_s = 2;
  if (has_estimated_queue_exit_time_s()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->estimated_queue_exit_time_s(), target);
  }

  // optional uint64 exit_time_deviation_s = 3;
  if (has_exit_time_deviation_s()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(3, this->exit_time_deviation_s(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.authentication.v2.client.LogonQueueState)
  return target;
}

// 0x000000014128C2D0
::google::protobuf::uint8* bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.authentication.v2.client.LogonQueueUpdateNotification)
  // optional .bgs.protocol.authentication.v2.client.LogonQueueState state = 1;
  if (has_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->state(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.authentication.v2.client.LogonQueueUpdateNotification)
  return target;
}
