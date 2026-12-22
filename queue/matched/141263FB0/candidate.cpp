// bgs::protocol::channel::v2::server::ChannelStateChangedNotification::GetMetadata, as protoc wrote it in channel_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
namespace server {
extern const ::google::protobuf::Descriptor* ChannelStateChangedNotification_descriptor_;   // 0x0000000141F67790
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelStateChangedNotification_reflection_;   // 0x0000000141F67760
void protobuf_AssignDescriptorsOnce();   // 0x0000000141262CB0
}  // namespace server
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x0000000141263FB0
::google::protobuf::Metadata bgs::protocol::channel::v2::server::ChannelStateChangedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ChannelStateChangedNotification_descriptor_;
  metadata.reflection = ChannelStateChangedNotification_reflection_;
  return metadata;
}
