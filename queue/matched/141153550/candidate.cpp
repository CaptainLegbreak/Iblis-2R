// bgs::protocol::friends::v2::client::FriendStateAssignment::GetMetadata, as protoc wrote it in friends_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace friends {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* FriendStateAssignment_descriptor_;   // 0x0000000141E778C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* FriendStateAssignment_reflection_;   // 0x0000000141E77800
void protobuf_AssignDescriptorsOnce();   // 0x000000014114BD40
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x0000000141153550
::google::protobuf::Metadata bgs::protocol::friends::v2::client::FriendStateAssignment::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = FriendStateAssignment_descriptor_;
  metadata.reflection = FriendStateAssignment_reflection_;
  return metadata;
}
