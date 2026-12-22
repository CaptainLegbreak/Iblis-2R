// classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::SerializeWithCachedSizesToArray, as protoc wrote it in limited_time_event_common.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "rpc_external/v1/limited_time_event_common.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "rpc_external/v1/limited_time_event_common.ltcg.h"

// 0x000000014141CDC0
::google::protobuf::uint8* classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventStatus)
  // repeated .classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventModifier modifier = 1;
  for (int i = 0; i < this->modifier_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->modifier(i), target);
  }

  // optional uint64 end_epoch = 2;
  if (has_end_epoch()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->end_epoch(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventStatus)
  return target;
}
