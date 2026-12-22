// bgs::protocol::channel::v2::SetAttributeRequest::GetMetadata, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* SetAttributeRequest_descriptor_;   // 0x0000000141F66BF0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SetAttributeRequest_reflection_;   // 0x0000000141F66CB0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411DE450
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411E6820
::google::protobuf::Metadata bgs::protocol::channel::v2::SetAttributeRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SetAttributeRequest_descriptor_;
  metadata.reflection = SetAttributeRequest_reflection_;
  return metadata;
}
