// bgs::protocol::channel::ChannelPrivilegeSet::GetMetadata, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
extern const ::google::protobuf::Descriptor* ChannelPrivilegeSet_descriptor_;   // 0x0000000141F67340
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelPrivilegeSet_reflection_;   // 0x0000000141F67350
void protobuf_AssignDescriptorsOnce();   // 0x0000000141236600
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x0000000141237ED0
::google::protobuf::Metadata bgs::protocol::channel::ChannelPrivilegeSet::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ChannelPrivilegeSet_descriptor_;
  metadata.reflection = ChannelPrivilegeSet_reflection_;
  return metadata;
}
