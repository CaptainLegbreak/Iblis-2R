// bgs::protocol::channel::v2::MemberDescription::GetMetadata, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* MemberDescription_descriptor_;   // 0x0000000141E773B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberDescription_reflection_;   // 0x0000000141E773D0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141116DA0
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x0000000141125960
::google::protobuf::Metadata bgs::protocol::channel::v2::MemberDescription::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = MemberDescription_descriptor_;
  metadata.reflection = MemberDescription_reflection_;
  return metadata;
}
