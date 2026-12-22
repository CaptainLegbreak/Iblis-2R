// bgs::protocol::RoleState::GetMetadata, as protoc wrote it in role_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/role_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* RoleState_descriptor_;   // 0x0000000141F67DE0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RoleState_reflection_;   // 0x0000000141F67DD8
void protobuf_AssignDescriptorsOnce();   // 0x00000001412B2E60
}  // namespace protocol
}  // namespace bgs

// 0x00000001412B5750
::google::protobuf::Metadata bgs::protocol::RoleState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = RoleState_descriptor_;
  metadata.reflection = RoleState_reflection_;
  return metadata;
}
