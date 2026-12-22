// bgs::protocol::SignedIntRange::GetMetadata, as protoc wrote it in range.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/range.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* SignedIntRange_descriptor_;   // 0x0000000141F67F30
extern const ::google::protobuf::internal::GeneratedMessageReflection* SignedIntRange_reflection_;   // 0x0000000141F67F28
void protobuf_AssignDescriptorsOnce();   // 0x00000001412C2D30
}  // namespace protocol
}  // namespace bgs

// 0x00000001412C3870
::google::protobuf::Metadata bgs::protocol::SignedIntRange::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SignedIntRange_descriptor_;
  metadata.reflection = SignedIntRange_reflection_;
  return metadata;
}
