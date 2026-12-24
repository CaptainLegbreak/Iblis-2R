// bgs::protocol::notification::v2::client::SendNotificationOptions::GetMetadata, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* SendNotificationOptions_descriptor_;   // 0x0000000141E782C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendNotificationOptions_reflection_;   // 0x0000000141E782A8
void protobuf_AssignDescriptorsOnce();   // 0x00000001411C7CD0
}  // namespace client
}  // namespace v2
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

// 0x00000001411C99E0
::google::protobuf::Metadata bgs::protocol::notification::v2::client::SendNotificationOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SendNotificationOptions_descriptor_;
  metadata.reflection = SendNotificationOptions_reflection_;
  return metadata;
}
