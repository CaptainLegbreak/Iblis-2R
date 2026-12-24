// bgs::protocol::friends::v2::client::GetReceivedInvitationsResponse::GetMetadata, as protoc wrote it in friends_service.pb.cc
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
extern const ::google::protobuf::Descriptor* GetReceivedInvitationsResponse_descriptor_;   // 0x0000000141E78198
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetReceivedInvitationsResponse_reflection_;   // 0x0000000141E781E0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411B7690
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

// 0x00000001411B9FD0
::google::protobuf::Metadata bgs::protocol::friends::v2::client::GetReceivedInvitationsResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetReceivedInvitationsResponse_descriptor_;
  metadata.reflection = GetReceivedInvitationsResponse_reflection_;
  return metadata;
}
