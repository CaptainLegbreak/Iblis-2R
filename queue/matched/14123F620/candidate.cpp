// bgs::protocol::friends::v2::client::GetFriendsResponse::GetMetadata, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace friends {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* GetFriendsResponse_descriptor_;   // 0x0000000141F67388
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetFriendsResponse_reflection_;   // 0x0000000141F673A0
void protobuf_AssignDescriptorsOnce();   // 0x000000014123BF00
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x000000014123F620
::google::protobuf::Metadata bgs::protocol::friends::v2::client::GetFriendsResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetFriendsResponse_descriptor_;
  metadata.reflection = GetFriendsResponse_reflection_;
  return metadata;
}
