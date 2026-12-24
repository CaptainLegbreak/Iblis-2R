// bgs::protocol::FanoutTarget::GetMetadata, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* FanoutTarget_descriptor_;   // 0x0000000141E785D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* FanoutTarget_reflection_;   // 0x0000000141E785B8
void protobuf_AssignDescriptorsOnce();   // 0x00000001411E5580
}  // namespace protocol
}  // namespace bgs

// 0x00000001411E8B60
::google::protobuf::Metadata bgs::protocol::FanoutTarget::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = FanoutTarget_descriptor_;
  metadata.reflection = FanoutTarget_reflection_;
  return metadata;
}
