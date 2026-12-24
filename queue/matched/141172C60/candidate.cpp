// bgs::protocol::channel::v2::SuggestionAddedNotification::GetMetadata, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
extern const ::google::protobuf::Descriptor* SuggestionAddedNotification_descriptor_;   // 0x0000000141E77968
extern const ::google::protobuf::internal::GeneratedMessageReflection* SuggestionAddedNotification_reflection_;   // 0x0000000141E77A68
void protobuf_AssignDescriptorsOnce();   // 0x0000000141159C10
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

// 0x0000000141172C60
::google::protobuf::Metadata bgs::protocol::channel::v2::SuggestionAddedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SuggestionAddedNotification_descriptor_;
  metadata.reflection = SuggestionAddedNotification_reflection_;
  return metadata;
}
