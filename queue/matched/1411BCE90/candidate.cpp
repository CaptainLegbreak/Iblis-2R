// bgs::protocol::friends::v2::client::RevokeInvitationRequest::GetMetadata, as protoc wrote it in friends_service.pb.cc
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
extern const ::google::protobuf::Descriptor* RevokeInvitationRequest_descriptor_;   // 0x0000000141E781C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* RevokeInvitationRequest_reflection_;   // 0x0000000141E780F8
void protobuf_AssignDescriptorsOnce();   // 0x00000001411B7690
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x00000001411BCE90
::google::protobuf::Metadata bgs::protocol::friends::v2::client::RevokeInvitationRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = RevokeInvitationRequest_descriptor_;
  metadata.reflection = RevokeInvitationRequest_reflection_;
  return metadata;
}
