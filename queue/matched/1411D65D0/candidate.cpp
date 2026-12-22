// bgs::protocol::friends::v2::client::UpdateFriendStateOptions::GetMetadata, as protoc wrote it in friends_types.pb.cc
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
extern const ::google::protobuf::Descriptor* UpdateFriendStateOptions_descriptor_;   // 0x0000000141F66AC8
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateFriendStateOptions_reflection_;   // 0x0000000141F66AF8
void protobuf_AssignDescriptorsOnce();   // 0x00000001411D0510
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x00000001411D65D0
::google::protobuf::Metadata bgs::protocol::friends::v2::client::UpdateFriendStateOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UpdateFriendStateOptions_descriptor_;
  metadata.reflection = UpdateFriendStateOptions_reflection_;
  return metadata;
}
