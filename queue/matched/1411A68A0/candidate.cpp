// bgs::protocol::channel::v2::Channel::GetMetadata, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* Channel_descriptor_;   // 0x0000000141F666B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* Channel_reflection_;   // 0x0000000141F66648
void protobuf_AssignDescriptorsOnce();   // 0x000000014119B460
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001411A68A0
::google::protobuf::Metadata bgs::protocol::channel::v2::Channel::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Channel_descriptor_;
  metadata.reflection = Channel_reflection_;
  return metadata;
}
