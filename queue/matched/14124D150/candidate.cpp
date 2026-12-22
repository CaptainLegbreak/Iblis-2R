// bgs::protocol::notification::v2::client::UserDescription::GetMetadata, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* UserDescription_descriptor_;   // 0x0000000141F67538
extern const ::google::protobuf::internal::GeneratedMessageReflection* UserDescription_reflection_;   // 0x0000000141F67520
void protobuf_AssignDescriptorsOnce();   // 0x000000014124C670
}  // namespace client
}  // namespace v2
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

// 0x000000014124D150
::google::protobuf::Metadata bgs::protocol::notification::v2::client::UserDescription::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UserDescription_descriptor_;
  metadata.reflection = UserDescription_reflection_;
  return metadata;
}
