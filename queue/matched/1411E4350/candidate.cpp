// bgs::protocol::channel::v2::GetPublicChannelTypesResponse::GetMetadata, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* GetPublicChannelTypesResponse_descriptor_;   // 0x0000000141F66BE0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetPublicChannelTypesResponse_reflection_;   // 0x0000000141F66D70
void protobuf_AssignDescriptorsOnce();   // 0x00000001411DE450
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411E4350
::google::protobuf::Metadata bgs::protocol::channel::v2::GetPublicChannelTypesResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetPublicChannelTypesResponse_descriptor_;
  metadata.reflection = GetPublicChannelTypesResponse_reflection_;
  return metadata;
}
