// bgs::protocol::channel::v2::GetPublicChannelTypesRequest::GetMetadata, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* GetPublicChannelTypesRequest_descriptor_;   // 0x0000000141F66D08
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetPublicChannelTypesRequest_reflection_;   // 0x0000000141F66DF0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411DE450
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411E3BE0
::google::protobuf::Metadata bgs::protocol::channel::v2::GetPublicChannelTypesRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetPublicChannelTypesRequest_descriptor_;
  metadata.reflection = GetPublicChannelTypesRequest_reflection_;
  return metadata;
}
