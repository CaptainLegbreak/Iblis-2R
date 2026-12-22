// bgs::protocol::UnsignedFieldRestriction::GetMetadata, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* UnsignedFieldRestriction_descriptor_;   // 0x0000000141F67B30
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsignedFieldRestriction_reflection_;   // 0x0000000141F67B58
void protobuf_AssignDescriptorsOnce();   // 0x000000014128EA00
}  // namespace protocol
}  // namespace bgs

// 0x0000000141292F70
::google::protobuf::Metadata bgs::protocol::UnsignedFieldRestriction::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UnsignedFieldRestriction_descriptor_;
  metadata.reflection = UnsignedFieldRestriction_reflection_;
  return metadata;
}
