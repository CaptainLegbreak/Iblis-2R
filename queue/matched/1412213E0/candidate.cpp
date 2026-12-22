// bgs::protocol::presence::v1::BatchSubscribeRequest::GetMetadata, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* BatchSubscribeRequest_descriptor_;   // 0x0000000141F67178
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchSubscribeRequest_reflection_;   // 0x0000000141F671D0
void protobuf_AssignDescriptorsOnce();   // 0x000000014121CF70
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x00000001412213E0
::google::protobuf::Metadata bgs::protocol::presence::v1::BatchSubscribeRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BatchSubscribeRequest_descriptor_;
  metadata.reflection = BatchSubscribeRequest_reflection_;
  return metadata;
}
