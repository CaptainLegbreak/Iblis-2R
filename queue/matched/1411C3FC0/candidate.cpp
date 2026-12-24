// bgs::protocol::friends::v2::client::UpdateFriendStateNotification::GetMetadata, as protoc wrote it in friends_listener.pb.cc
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
extern const ::google::protobuf::Descriptor* UpdateFriendStateNotification_descriptor_;   // 0x0000000141E78248
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateFriendStateNotification_reflection_;   // 0x0000000141E78240
void protobuf_AssignDescriptorsOnce();   // 0x00000001411C0610
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x00000001411C3FC0
::google::protobuf::Metadata bgs::protocol::friends::v2::client::UpdateFriendStateNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UpdateFriendStateNotification_descriptor_;
  metadata.reflection = UpdateFriendStateNotification_reflection_;
  return metadata;
}
