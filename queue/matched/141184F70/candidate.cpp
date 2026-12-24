// bgs::protocol::SemanticVersion::GetMetadata, as protoc wrote it in semantic_version.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/semantic_version.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* SemanticVersion_descriptor_;   // 0x0000000141E77D18
extern const ::google::protobuf::internal::GeneratedMessageReflection* SemanticVersion_reflection_;   // 0x0000000141E77D10
void protobuf_AssignDescriptorsOnce();   // 0x00000001411842E0
}  // namespace protocol
}  // namespace bgs

// 0x0000000141184F70
::google::protobuf::Metadata bgs::protocol::SemanticVersion::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SemanticVersion_descriptor_;
  metadata.reflection = SemanticVersion_reflection_;
  return metadata;
}
