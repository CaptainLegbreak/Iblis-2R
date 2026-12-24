// bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification::GetMetadata, as protoc wrote it in block_list_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace block_list {
namespace v1 {
namespace client {
extern const ::google::protobuf::Descriptor* BlockedPlayerRemovedNotification_descriptor_;   // 0x0000000141E78B50
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockedPlayerRemovedNotification_reflection_;   // 0x0000000141E78B30
void protobuf_AssignDescriptorsOnce();   // 0x000000014122B060
}  // namespace client
}  // namespace v1
}  // namespace block_list
}  // namespace protocol
}  // namespace bgs

// 0x000000014122BD80
::google::protobuf::Metadata bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BlockedPlayerRemovedNotification_descriptor_;
  metadata.reflection = BlockedPlayerRemovedNotification_reflection_;
  return metadata;
}
