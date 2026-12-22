// bgs::protocol::presence::v1::UpdateRequest::GetMetadata, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* UpdateRequest_descriptor_;   // 0x0000000141F671B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateRequest_reflection_;   // 0x0000000141F67190
void protobuf_AssignDescriptorsOnce();   // 0x000000014121CF70
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x000000014121F930
::google::protobuf::Metadata bgs::protocol::presence::v1::UpdateRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UpdateRequest_descriptor_;
  metadata.reflection = UpdateRequest_reflection_;
  return metadata;
}
