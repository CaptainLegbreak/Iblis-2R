// bgs::protocol::channel::v2::MemberRoleChangedNotification::GetMetadata, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* MemberRoleChangedNotification_descriptor_;   // 0x0000000141F66C70
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberRoleChangedNotification_reflection_;   // 0x0000000141F66C00
void protobuf_AssignDescriptorsOnce();   // 0x00000001411DE450
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411F25D0
::google::protobuf::Metadata bgs::protocol::channel::v2::MemberRoleChangedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = MemberRoleChangedNotification_descriptor_;
  metadata.reflection = MemberRoleChangedNotification_reflection_;
  return metadata;
}
