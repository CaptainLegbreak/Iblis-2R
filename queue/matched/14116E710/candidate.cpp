// bgs::protocol::channel::v2::AttributeChangedNotification::GetMetadata, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* AttributeChangedNotification_descriptor_;   // 0x0000000141E77940
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeChangedNotification_reflection_;   // 0x0000000141E77B60
void protobuf_AssignDescriptorsOnce();   // 0x0000000141159C10
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x000000014116E710
::google::protobuf::Metadata bgs::protocol::channel::v2::AttributeChangedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AttributeChangedNotification_descriptor_;
  metadata.reflection = AttributeChangedNotification_reflection_;
  return metadata;
}
