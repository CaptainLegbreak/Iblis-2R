// bgs::protocol::MessageFieldRestriction::GetMetadata, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* MessageFieldRestriction_descriptor_;   // 0x0000000141F67B60
extern const ::google::protobuf::internal::GeneratedMessageReflection* MessageFieldRestriction_reflection_;   // 0x0000000141F67B70
void protobuf_AssignDescriptorsOnce();   // 0x000000014128EA00
}  // namespace protocol
}  // namespace bgs

// 0x00000001412946F0
::google::protobuf::Metadata bgs::protocol::MessageFieldRestriction::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = MessageFieldRestriction_descriptor_;
  metadata.reflection = MessageFieldRestriction_reflection_;
  return metadata;
}
