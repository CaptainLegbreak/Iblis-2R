// bgs::protocol::GetEventOptions::SerializeWithCachedSizesToArray, as protoc wrote it in event_view_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/event_view_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/event_view_types.ltcg.h"

// 0x0000000141257080
::google::protobuf::uint8* bgs::protocol::GetEventOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.GetEventOptions)
  // optional uint64 fetch_from = 1;
  if (has_fetch_from()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->fetch_from(), target);
  }

  // optional uint64 fetch_until = 2;
  if (has_fetch_until()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->fetch_until(), target);
  }

  // optional uint32 max_events = 3;
  if (has_max_events()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->max_events(), target);
  }

  // optional .bgs.protocol.EventOrder order = 4;
  if (has_order()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      4, this->order(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.GetEventOptions)
  return target;
}
