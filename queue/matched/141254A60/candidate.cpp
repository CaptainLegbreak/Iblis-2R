// bgs::protocol::notification::v1::Subscription::GetMetadata, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
extern const ::google::protobuf::Descriptor* Subscription_descriptor_;   // 0x0000000141F675D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Subscription_reflection_;   // 0x0000000141F675C8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141252B10
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

// 0x0000000141254A60
::google::protobuf::Metadata bgs::protocol::notification::v1::Subscription::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Subscription_descriptor_;
  metadata.reflection = Subscription_reflection_;
  return metadata;
}
