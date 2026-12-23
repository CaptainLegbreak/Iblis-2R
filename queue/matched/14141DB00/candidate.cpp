// classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventModifier::SerializeWithCachedSizesToArray, as protoc wrote it in limited_time_event_common.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "rpc_external/v1/limited_time_event_common.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "rpc_external/v1/limited_time_event_common.ltcg.h"

// limited_time_event_common.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventIntegerParam::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventIntegerParam)
  // optional int64 value_integer = 1;
  if (has_value_integer()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt64ToArray(1, this->value_integer(), target);
  }

  // optional int64 value_param = 2;
  if (has_value_param()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt64ToArray(2, this->value_param(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventIntegerParam)
  return target;
}

// 0x000000014141DB00
::google::protobuf::uint8* classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventModifier::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventModifier)
  // optional .classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventModifiers modifier = 1;
  if (has_modifier()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      1, this->modifier(), target);
  }

  // optional int64 value_integer = 2;
  if (has_value_integer()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt64ToArray(2, this->value_integer(), target);
  }

  // optional .classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventIntegerParam value_integer_param = 3;
  if (has_value_integer_param()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->value_integer_param(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventModifier)
  return target;
}
