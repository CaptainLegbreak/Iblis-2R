// bgs::protocol::friends::v2::client::SentInvitationAddedNotification::GetMetadata, as protoc wrote it in friends_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace friends {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* SentInvitationAddedNotification_descriptor_;   // 0x0000000141E78260
extern const ::google::protobuf::internal::GeneratedMessageReflection* SentInvitationAddedNotification_reflection_;   // 0x0000000141E78290
void protobuf_AssignDescriptorsOnce();   // 0x00000001411C0610
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x00000001411C3170
::google::protobuf::Metadata bgs::protocol::friends::v2::client::SentInvitationAddedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SentInvitationAddedNotification_descriptor_;
  metadata.reflection = SentInvitationAddedNotification_reflection_;
  return metadata;
}
