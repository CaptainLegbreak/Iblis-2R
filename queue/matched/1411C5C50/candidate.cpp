// bgs::protocol::EntityId::GetMetadata, as protoc wrote it in entity_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/entity_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* EntityId_descriptor_;   // 0x0000000141F66960
extern const ::google::protobuf::internal::GeneratedMessageReflection* EntityId_reflection_;   // 0x0000000141F66958
void protobuf_AssignDescriptorsOnce();   // 0x00000001411C5170
}  // namespace protocol
}  // namespace bgs

// 0x00000001411C5C50
::google::protobuf::Metadata bgs::protocol::EntityId::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = EntityId_descriptor_;
  metadata.reflection = EntityId_reflection_;
  return metadata;
}
