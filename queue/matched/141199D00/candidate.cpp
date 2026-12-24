// bgs::protocol::presence::v1::SubscribeRequest::GetMetadata, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E77F78
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141E77F80
void protobuf_AssignDescriptorsOnce();   // 0x0000000141198700
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x0000000141199D00
::google::protobuf::Metadata bgs::protocol::presence::v1::SubscribeRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SubscribeRequest_descriptor_;
  metadata.reflection = SubscribeRequest_reflection_;
  return metadata;
}
