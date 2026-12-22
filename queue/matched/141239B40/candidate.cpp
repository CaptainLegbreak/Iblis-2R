// bgs::protocol::channel::ChannelRoleSet::GetMetadata, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
extern const ::google::protobuf::Descriptor* ChannelRoleSet_descriptor_;   // 0x0000000141F67358
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelRoleSet_reflection_;   // 0x0000000141F67360
void protobuf_AssignDescriptorsOnce();   // 0x0000000141236600
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x0000000141239B40
::google::protobuf::Metadata bgs::protocol::channel::ChannelRoleSet::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ChannelRoleSet_descriptor_;
  metadata.reflection = ChannelRoleSet_reflection_;
  return metadata;
}
