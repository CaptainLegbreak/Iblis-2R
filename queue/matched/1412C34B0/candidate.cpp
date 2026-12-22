// bgs::protocol::UnsignedIntRange::GetMetadata, as protoc wrote it in range.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/range.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* UnsignedIntRange_descriptor_;   // 0x0000000141F67F18
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsignedIntRange_reflection_;   // 0x0000000141F67F10
void protobuf_AssignDescriptorsOnce();   // 0x00000001412C2D30
}  // namespace protocol
}  // namespace bgs

// 0x00000001412C34B0
::google::protobuf::Metadata bgs::protocol::UnsignedIntRange::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UnsignedIntRange_descriptor_;
  metadata.reflection = UnsignedIntRange_reflection_;
  return metadata;
}
