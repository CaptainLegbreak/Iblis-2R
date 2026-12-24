// bgs::protocol::notification::v1::PublishRequest::GetMetadata, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
extern const ::google::protobuf::Descriptor* PublishRequest_descriptor_;   // 0x0000000141E78328
extern const ::google::protobuf::internal::GeneratedMessageReflection* PublishRequest_reflection_;   // 0x0000000141E78318
void protobuf_AssignDescriptorsOnce();   // 0x00000001411CBCD0
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

// 0x00000001411CD520
::google::protobuf::Metadata bgs::protocol::notification::v1::PublishRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = PublishRequest_descriptor_;
  metadata.reflection = PublishRequest_reflection_;
  return metadata;
}
