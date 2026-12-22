// bgs::protocol::channel::v2::ChannelMembershipState::GetMetadata, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* ChannelMembershipState_descriptor_;   // 0x0000000141F66590
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelMembershipState_reflection_;   // 0x0000000141F66678
void protobuf_AssignDescriptorsOnce();   // 0x000000014119B460
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411A83D0
::google::protobuf::Metadata bgs::protocol::channel::v2::ChannelMembershipState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ChannelMembershipState_descriptor_;
  metadata.reflection = ChannelMembershipState_reflection_;
  return metadata;
}
