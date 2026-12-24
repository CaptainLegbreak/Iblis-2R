// bgs::protocol::channel::v2::server::MemberStateChangedNotification::GetMetadata, as protoc wrote it in channel_listener.pb.cc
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
extern const ::google::protobuf::Descriptor* MemberStateChangedNotification_descriptor_;   // 0x0000000141E78528
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberStateChangedNotification_reflection_;   // 0x0000000141E784E0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411DE310
}  // namespace server
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411E14E0
::google::protobuf::Metadata bgs::protocol::channel::v2::server::MemberStateChangedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = MemberStateChangedNotification_descriptor_;
  metadata.reflection = MemberStateChangedNotification_reflection_;
  return metadata;
}
