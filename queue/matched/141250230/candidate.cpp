// bgs::protocol::notification::v2::client::SendNotificationRequest::GetMetadata, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* SendNotificationRequest_descriptor_;   // 0x0000000141F67568
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendNotificationRequest_reflection_;   // 0x0000000141F67578
void protobuf_AssignDescriptorsOnce();   // 0x000000014124F760
}  // namespace client
}  // namespace v2
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

// 0x0000000141250230
::google::protobuf::Metadata bgs::protocol::notification::v2::client::SendNotificationRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SendNotificationRequest_descriptor_;
  metadata.reflection = SendNotificationRequest_reflection_;
  return metadata;
}
