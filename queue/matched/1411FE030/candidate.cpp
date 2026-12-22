// bgs::protocol::channel::v2::membership::ReceivedInvitationRemovedNotification::GetMetadata, as protoc wrote it in channel_membership_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_membership_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
namespace membership {
extern const ::google::protobuf::Descriptor* ReceivedInvitationRemovedNotification_descriptor_;   // 0x0000000141F66E88
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitationRemovedNotification_reflection_;   // 0x0000000141F66E78
void protobuf_AssignDescriptorsOnce();   // 0x00000001411F94C0
}  // namespace membership
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411FE030
::google::protobuf::Metadata bgs::protocol::channel::v2::membership::ReceivedInvitationRemovedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ReceivedInvitationRemovedNotification_descriptor_;
  metadata.reflection = ReceivedInvitationRemovedNotification_reflection_;
  return metadata;
}
