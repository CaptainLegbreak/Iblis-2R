// bgs::protocol::friends::v2::client::AcceptInvitationRequest::GetMetadata, as protoc wrote it in friends_service.pb.cc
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
extern const ::google::protobuf::Descriptor* AcceptInvitationRequest_descriptor_;   // 0x0000000141E78160
extern const ::google::protobuf::internal::GeneratedMessageReflection* AcceptInvitationRequest_reflection_;   // 0x0000000141E78100
void protobuf_AssignDescriptorsOnce();   // 0x00000001411B7690
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x00000001411BD9D0
::google::protobuf::Metadata bgs::protocol::friends::v2::client::AcceptInvitationRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AcceptInvitationRequest_descriptor_;
  metadata.reflection = AcceptInvitationRequest_reflection_;
  return metadata;
}
