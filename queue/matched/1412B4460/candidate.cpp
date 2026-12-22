// bgs::protocol::Role::GetMetadata, as protoc wrote it in role_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/role_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* Role_descriptor_;   // 0x0000000141F67DC8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Role_reflection_;   // 0x0000000141F67DE8
void protobuf_AssignDescriptorsOnce();   // 0x00000001412B2E60
}  // namespace protocol
}  // namespace bgs

// 0x00000001412B4460
::google::protobuf::Metadata bgs::protocol::Role::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Role_descriptor_;
  metadata.reflection = Role_reflection_;
  return metadata;
}
