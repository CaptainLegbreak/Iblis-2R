// bgs::protocol::channel::v1::MemberState::GetMetadata, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
extern const ::google::protobuf::Descriptor* MemberState_descriptor_;   // 0x0000000141F67BC0
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberState_reflection_;   // 0x0000000141F67C00
void protobuf_AssignDescriptorsOnce();   // 0x0000000141297970
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x000000014129D7E0
::google::protobuf::Metadata bgs::protocol::channel::v1::MemberState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = MemberState_descriptor_;
  metadata.reflection = MemberState_reflection_;
  return metadata;
}
