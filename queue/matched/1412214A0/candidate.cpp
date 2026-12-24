// bgs::protocol::InvitationParams::GetMetadata, as protoc wrote it in invitation_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/invitation_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* InvitationParams_descriptor_;   // 0x0000000141E78A68
extern const ::google::protobuf::internal::GeneratedMessageReflection* InvitationParams_reflection_;   // 0x0000000141E78A70
void protobuf_AssignDescriptorsOnce();   // 0x000000014121F820
}  // namespace protocol
}  // namespace bgs

// 0x00000001412214A0
::google::protobuf::Metadata bgs::protocol::InvitationParams::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = InvitationParams_descriptor_;
  metadata.reflection = InvitationParams_reflection_;
  return metadata;
}
