// bgs::protocol::friends::v2::client::RevokeAllInvitationsRequest::GetMetadata, as protoc wrote it in friends_service.pb.cc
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
extern const ::google::protobuf::Descriptor* RevokeAllInvitationsRequest_descriptor_;   // 0x0000000141E781D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* RevokeAllInvitationsRequest_reflection_;   // 0x0000000141E78128
void protobuf_AssignDescriptorsOnce();   // 0x00000001411B7690
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x00000001411BD0E0
::google::protobuf::Metadata bgs::protocol::friends::v2::client::RevokeAllInvitationsRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = RevokeAllInvitationsRequest_descriptor_;
  metadata.reflection = RevokeAllInvitationsRequest_reflection_;
  return metadata;
}
