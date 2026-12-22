// bgs::protocol::channel::v2::UniqueChannelType::GetMetadata, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* UniqueChannelType_descriptor_;   // 0x0000000141F665B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* UniqueChannelType_reflection_;   // 0x0000000141F66680
void protobuf_AssignDescriptorsOnce();   // 0x000000014119B460
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x000000014119DCB0
::google::protobuf::Metadata bgs::protocol::channel::v2::UniqueChannelType::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UniqueChannelType_descriptor_;
  metadata.reflection = UniqueChannelType_reflection_;
  return metadata;
}
