// classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventModifier::SerializeWithCachedSizes, as protoc wrote it in limited_time_event_common.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "rpc_external/v1/limited_time_event_common.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014141D9F0
void classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventModifier::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventModifier)
  // optional .classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventModifiers modifier = 1;
  if (has_modifier()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      1, this->modifier(), output);
  }

  // optional int64 value_integer = 2;
  if (has_value_integer()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt64(2, this->value_integer(), output);
  }

  // optional .classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventIntegerParam value_integer_param = 3;
  if (has_value_integer_param()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->value_integer_param(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventModifier)
}
