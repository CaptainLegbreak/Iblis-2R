// bgs::protocol::channel::v2::ActiveChannelDescription::GetMetadata, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* ActiveChannelDescription_descriptor_;   // 0x0000000141E78C10
extern const ::google::protobuf::internal::GeneratedMessageReflection* ActiveChannelDescription_reflection_;   // 0x0000000141E78C18
void protobuf_AssignDescriptorsOnce();   // 0x0000000141234B20
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x0000000141238490
::google::protobuf::Metadata bgs::protocol::channel::v2::ActiveChannelDescription::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ActiveChannelDescription_descriptor_;
  metadata.reflection = ActiveChannelDescription_reflection_;
  return metadata;
}
