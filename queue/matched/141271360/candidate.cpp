// bgs::protocol::channel::v1::ChannelId::GetMetadata, as protoc wrote it in channel_id.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/channel_id.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
extern const ::google::protobuf::Descriptor* ChannelId_descriptor_;   // 0x0000000141F67850
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelId_reflection_;   // 0x0000000141F67858
void protobuf_AssignDescriptorsOnce();   // 0x00000001412707A0
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x0000000141271360
::google::protobuf::Metadata bgs::protocol::channel::v1::ChannelId::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ChannelId_descriptor_;
  metadata.reflection = ChannelId_reflection_;
  return metadata;
}
