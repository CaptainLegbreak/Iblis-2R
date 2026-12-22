// bgs::protocol::SignedFieldRestriction::GetMetadata, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* SignedFieldRestriction_descriptor_;   // 0x0000000141F67AF0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SignedFieldRestriction_reflection_;   // 0x0000000141F67B48
void protobuf_AssignDescriptorsOnce();   // 0x000000014128EA00
}  // namespace protocol
}  // namespace bgs

// 0x00000001412928B0
::google::protobuf::Metadata bgs::protocol::SignedFieldRestriction::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SignedFieldRestriction_descriptor_;
  metadata.reflection = SignedFieldRestriction_reflection_;
  return metadata;
}
