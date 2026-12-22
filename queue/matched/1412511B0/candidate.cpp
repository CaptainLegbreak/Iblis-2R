// bgs::protocol::notification::v1::SubscribeRequest::GetMetadata, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141F675A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141F675B0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141250670
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

// 0x00000001412511B0
::google::protobuf::Metadata bgs::protocol::notification::v1::SubscribeRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SubscribeRequest_descriptor_;
  metadata.reflection = SubscribeRequest_reflection_;
  return metadata;
}
