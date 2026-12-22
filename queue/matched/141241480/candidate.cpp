// bgs::protocol::friends::v2::client::SendInvitationRequest::GetMetadata, as protoc wrote it in friends_service.pb.cc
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
extern const ::google::protobuf::Descriptor* SendInvitationRequest_descriptor_;   // 0x0000000141F67440
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendInvitationRequest_reflection_;   // 0x0000000141F673D8
void protobuf_AssignDescriptorsOnce();   // 0x000000014123BF00
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x0000000141241480
::google::protobuf::Metadata bgs::protocol::friends::v2::client::SendInvitationRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SendInvitationRequest_descriptor_;
  metadata.reflection = SendInvitationRequest_reflection_;
  return metadata;
}
