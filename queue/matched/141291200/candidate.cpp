// bgs::protocol::FieldRestriction::GetMetadata, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* FieldRestriction_descriptor_;   // 0x0000000141F67B38
extern const ::google::protobuf::internal::GeneratedMessageReflection* FieldRestriction_reflection_;   // 0x0000000141F67B00
void protobuf_AssignDescriptorsOnce();   // 0x000000014128EA00
}  // namespace protocol
}  // namespace bgs

// 0x0000000141291200
::google::protobuf::Metadata bgs::protocol::FieldRestriction::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = FieldRestriction_descriptor_;
  metadata.reflection = FieldRestriction_reflection_;
  return metadata;
}
