// bgs::protocol::SemanticVersion::GetMetadata, as protoc wrote it in semantic_version.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/semantic_version.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* SemanticVersion_descriptor_;   // 0x0000000141F66F88
extern const ::google::protobuf::internal::GeneratedMessageReflection* SemanticVersion_reflection_;   // 0x0000000141F66F80
void protobuf_AssignDescriptorsOnce();   // 0x0000000141208B20
}  // namespace protocol
}  // namespace bgs

// 0x00000001412097B0
::google::protobuf::Metadata bgs::protocol::SemanticVersion::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SemanticVersion_descriptor_;
  metadata.reflection = SemanticVersion_reflection_;
  return metadata;
}
