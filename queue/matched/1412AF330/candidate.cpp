// bgs::protocol::presence::v1::StateChangedNotification::GetMetadata, as protoc wrote it in presence_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* StateChangedNotification_descriptor_;   // 0x0000000141F67D90
extern const ::google::protobuf::internal::GeneratedMessageReflection* StateChangedNotification_reflection_;   // 0x0000000141F67D98
void protobuf_AssignDescriptorsOnce();   // 0x00000001412ADF60
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x00000001412AF330
::google::protobuf::Metadata bgs::protocol::presence::v1::StateChangedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = StateChangedNotification_descriptor_;
  metadata.reflection = StateChangedNotification_reflection_;
  return metadata;
}
