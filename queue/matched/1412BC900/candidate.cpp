// bgs::protocol::channel::v2::MemberStateAssignment::GetMetadata, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* MemberStateAssignment_descriptor_;   // 0x0000000141F67E68
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberStateAssignment_reflection_;   // 0x0000000141F67E70
void protobuf_AssignDescriptorsOnce();   // 0x00000001412B9670
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001412BC900
::google::protobuf::Metadata bgs::protocol::channel::v2::MemberStateAssignment::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = MemberStateAssignment_descriptor_;
  metadata.reflection = MemberStateAssignment_reflection_;
  return metadata;
}
