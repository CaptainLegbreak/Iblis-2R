// bgs::protocol::presence::v1::ChannelState::GetMetadata, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* ChannelState_descriptor_;   // 0x0000000141E77288
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelState_reflection_;   // 0x0000000141E77290
void protobuf_AssignDescriptorsOnce();   // 0x000000014110E140
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x00000001411118B0
::google::protobuf::Metadata bgs::protocol::presence::v1::ChannelState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ChannelState_descriptor_;
  metadata.reflection = ChannelState_reflection_;
  return metadata;
}
