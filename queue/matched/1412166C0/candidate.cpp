// bgs::protocol::channel::v1::ChannelInfo::GetMetadata, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
extern const ::google::protobuf::Descriptor* ChannelInfo_descriptor_;   // 0x0000000141E78940
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelInfo_reflection_;   // 0x0000000141E789B8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141212E20
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x00000001412166C0
::google::protobuf::Metadata bgs::protocol::channel::v1::ChannelInfo::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ChannelInfo_descriptor_;
  metadata.reflection = ChannelInfo_reflection_;
  return metadata;
}
