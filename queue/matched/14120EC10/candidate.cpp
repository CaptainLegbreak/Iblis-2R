// bgs::protocol::FloatFieldRestriction::GetMetadata, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* FloatFieldRestriction_descriptor_;   // 0x0000000141E78910
extern const ::google::protobuf::internal::GeneratedMessageReflection* FloatFieldRestriction_reflection_;   // 0x0000000141E78898
void protobuf_AssignDescriptorsOnce();   // 0x0000000141209EB0
}  // namespace protocol
}  // namespace bgs

// 0x000000014120EC10
::google::protobuf::Metadata bgs::protocol::FloatFieldRestriction::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = FloatFieldRestriction_descriptor_;
  metadata.reflection = FloatFieldRestriction_reflection_;
  return metadata;
}
