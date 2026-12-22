// bgs::protocol::channel::v2::InvitationRemovedNotification::GetMetadata, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* InvitationRemovedNotification_descriptor_;   // 0x0000000141F66C98
extern const ::google::protobuf::internal::GeneratedMessageReflection* InvitationRemovedNotification_reflection_;   // 0x0000000141F66CD0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411DE450
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411F6860
::google::protobuf::Metadata bgs::protocol::channel::v2::InvitationRemovedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = InvitationRemovedNotification_descriptor_;
  metadata.reflection = InvitationRemovedNotification_reflection_;
  return metadata;
}
