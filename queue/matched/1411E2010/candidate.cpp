// bgs::protocol::channel::v2::DissolveChannelRequest::GetMetadata, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* DissolveChannelRequest_descriptor_;   // 0x0000000141F66D48
extern const ::google::protobuf::internal::GeneratedMessageReflection* DissolveChannelRequest_reflection_;   // 0x0000000141F66C60
void protobuf_AssignDescriptorsOnce();   // 0x00000001411DE450
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411E2010
::google::protobuf::Metadata bgs::protocol::channel::v2::DissolveChannelRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = DissolveChannelRequest_descriptor_;
  metadata.reflection = DissolveChannelRequest_reflection_;
  return metadata;
}
