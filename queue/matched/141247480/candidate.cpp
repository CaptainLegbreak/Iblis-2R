// bgs::protocol::friends::v2::client::ReceivedInvitationRemovedNotification::GetMetadata, as protoc wrote it in friends_listener.pb.cc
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
extern const ::google::protobuf::Descriptor* ReceivedInvitationRemovedNotification_descriptor_;   // 0x0000000141F674F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitationRemovedNotification_reflection_;   // 0x0000000141F674E0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141244FB0
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x0000000141247480
::google::protobuf::Metadata bgs::protocol::friends::v2::client::ReceivedInvitationRemovedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ReceivedInvitationRemovedNotification_descriptor_;
  metadata.reflection = ReceivedInvitationRemovedNotification_reflection_;
  return metadata;
}
