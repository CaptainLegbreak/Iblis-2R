// bgs::protocol::presence::v1::BatchUnsubscribeRequest::GetMetadata, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* BatchUnsubscribeRequest_descriptor_;   // 0x0000000141F671C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchUnsubscribeRequest_reflection_;   // 0x0000000141F671C8
void protobuf_AssignDescriptorsOnce();   // 0x000000014121CF70
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x0000000141222A10
::google::protobuf::Metadata bgs::protocol::presence::v1::BatchUnsubscribeRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BatchUnsubscribeRequest_descriptor_;
  metadata.reflection = BatchUnsubscribeRequest_reflection_;
  return metadata;
}
