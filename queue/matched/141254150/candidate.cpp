// bgs::protocol::notification::v1::TargetIdentity::GetMetadata, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
extern const ::google::protobuf::Descriptor* TargetIdentity_descriptor_;   // 0x0000000141F675B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* TargetIdentity_reflection_;   // 0x0000000141F675C0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141252B10
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

// 0x0000000141254150
::google::protobuf::Metadata bgs::protocol::notification::v1::TargetIdentity::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = TargetIdentity_descriptor_;
  metadata.reflection = TargetIdentity_reflection_;
  return metadata;
}
