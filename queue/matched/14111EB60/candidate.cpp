// bgs::protocol::channel::v2::FindChannelOptions::GetMetadata, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* FindChannelOptions_descriptor_;   // 0x0000000141E77310
extern const ::google::protobuf::internal::GeneratedMessageReflection* FindChannelOptions_reflection_;   // 0x0000000141E77438
void protobuf_AssignDescriptorsOnce();   // 0x0000000141116DA0
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x000000014111EB60
::google::protobuf::Metadata bgs::protocol::channel::v2::FindChannelOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = FindChannelOptions_descriptor_;
  metadata.reflection = FindChannelOptions_reflection_;
  return metadata;
}
