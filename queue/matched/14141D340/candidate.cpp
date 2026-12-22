// classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::GetMetadata, as protoc wrote it in limited_time_event_common.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "rpc_external/v1/limited_time_event_common.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace classic {
namespace protocol {
namespace common_client {
namespace v1 {
namespace limited_time_event {
extern const ::google::protobuf::Descriptor* LimitedTimeEventStatus_descriptor_;   // 0x0000000141F68438
extern const ::google::protobuf::internal::GeneratedMessageReflection* LimitedTimeEventStatus_reflection_;   // 0x0000000141F68428
void protobuf_AssignDescriptorsOnce();   // 0x000000014141C460
}  // namespace limited_time_event
}  // namespace v1
}  // namespace common_client
}  // namespace protocol
}  // namespace classic

// 0x000000014141D340
::google::protobuf::Metadata classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = LimitedTimeEventStatus_descriptor_;
  metadata.reflection = LimitedTimeEventStatus_reflection_;
  return metadata;
}
