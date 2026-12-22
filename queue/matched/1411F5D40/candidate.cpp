// bgs::protocol::channel::v2::InvitationAddedNotification::GetMetadata, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* InvitationAddedNotification_descriptor_;   // 0x0000000141F66DB0
extern const ::google::protobuf::internal::GeneratedMessageReflection* InvitationAddedNotification_reflection_;   // 0x0000000141F66C38
void protobuf_AssignDescriptorsOnce();   // 0x00000001411DE450
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411F5D40
::google::protobuf::Metadata bgs::protocol::channel::v2::InvitationAddedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = InvitationAddedNotification_descriptor_;
  metadata.reflection = InvitationAddedNotification_reflection_;
  return metadata;
}
