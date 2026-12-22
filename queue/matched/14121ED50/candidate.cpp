// bgs::protocol::presence::v1::UnsubscribeRequest::GetMetadata, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F67168
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141F671A8
void protobuf_AssignDescriptorsOnce();   // 0x000000014121CF70
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x000000014121ED50
::google::protobuf::Metadata bgs::protocol::presence::v1::UnsubscribeRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UnsubscribeRequest_descriptor_;
  metadata.reflection = UnsubscribeRequest_reflection_;
  return metadata;
}
