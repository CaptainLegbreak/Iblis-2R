// bgs::protocol::friends::v2::client::GetFriendsRequest::GetMetadata, as protoc wrote it in friends_service.pb.cc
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
extern const ::google::protobuf::Descriptor* GetFriendsRequest_descriptor_;   // 0x0000000141F67380
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetFriendsRequest_reflection_;   // 0x0000000141F67478
void protobuf_AssignDescriptorsOnce();   // 0x000000014123BF00
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x000000014123EF60
::google::protobuf::Metadata bgs::protocol::friends::v2::client::GetFriendsRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetFriendsRequest_descriptor_;
  metadata.reflection = GetFriendsRequest_reflection_;
  return metadata;
}
