// bgs::protocol::channel::v1::ListChannelsOptions::GetMetadata, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
extern const ::google::protobuf::Descriptor* ListChannelsOptions_descriptor_;   // 0x0000000141E789A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ListChannelsOptions_reflection_;   // 0x0000000141E78968
void protobuf_AssignDescriptorsOnce();   // 0x0000000141212E20
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x0000000141215090
::google::protobuf::Metadata bgs::protocol::channel::v1::ListChannelsOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ListChannelsOptions_descriptor_;
  metadata.reflection = ListChannelsOptions_reflection_;
  return metadata;
}
