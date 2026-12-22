// bgs::protocol::notification::v2::client::NotificationReceivedNotification::GetMetadata, as protoc wrote it in notification_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* NotificationReceivedNotification_descriptor_;   // 0x0000000141F67DF0
extern const ::google::protobuf::internal::GeneratedMessageReflection* NotificationReceivedNotification_reflection_;   // 0x0000000141F67E00
void protobuf_AssignDescriptorsOnce();   // 0x00000001412B66A0
}  // namespace client
}  // namespace v2
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

// 0x00000001412B6FF0
::google::protobuf::Metadata bgs::protocol::notification::v2::client::NotificationReceivedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = NotificationReceivedNotification_descriptor_;
  metadata.reflection = NotificationReceivedNotification_reflection_;
  return metadata;
}
