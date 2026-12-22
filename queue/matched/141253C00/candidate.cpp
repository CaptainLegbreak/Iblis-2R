// bgs::protocol::notification::v1::Target::GetMetadata, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
extern const ::google::protobuf::Descriptor* Target_descriptor_;   // 0x0000000141F675E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* Target_reflection_;   // 0x0000000141F675E8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141252B10
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

// 0x0000000141253C00
::google::protobuf::Metadata bgs::protocol::notification::v1::Target::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Target_descriptor_;
  metadata.reflection = Target_reflection_;
  return metadata;
}
