// bgs::protocol::SignedIntRange::GetMetadata, as protoc wrote it in range.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/range.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* SignedIntRange_descriptor_;   // 0x0000000141E78CC0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SignedIntRange_reflection_;   // 0x0000000141E78CB8
void protobuf_AssignDescriptorsOnce();   // 0x000000014123E1E0
}  // namespace protocol
}  // namespace bgs

// 0x000000014123ED20
::google::protobuf::Metadata bgs::protocol::SignedIntRange::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SignedIntRange_descriptor_;
  metadata.reflection = SignedIntRange_reflection_;
  return metadata;
}
