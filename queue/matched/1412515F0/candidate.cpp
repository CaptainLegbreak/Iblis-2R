// bgs::protocol::notification::v1::UnsubscribeRequest::GetMetadata, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F67580
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141F675A0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141250670
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

// 0x00000001412515F0
::google::protobuf::Metadata bgs::protocol::notification::v1::UnsubscribeRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UnsubscribeRequest_descriptor_;
  metadata.reflection = UnsubscribeRequest_reflection_;
  return metadata;
}
