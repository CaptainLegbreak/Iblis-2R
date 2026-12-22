// bgs::protocol::block_list::v1::client::BlockedPlayerAddedNotification::GetMetadata, as protoc wrote it in block_list_listener.pb.cc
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
extern const ::google::protobuf::Descriptor* BlockedPlayerAddedNotification_descriptor_;   // 0x0000000141F67DA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockedPlayerAddedNotification_reflection_;   // 0x0000000141F67DB0
void protobuf_AssignDescriptorsOnce();   // 0x00000001412AFBB0
}  // namespace client
}  // namespace v1
}  // namespace block_list
}  // namespace protocol
}  // namespace bgs

// 0x00000001412B0520
::google::protobuf::Metadata bgs::protocol::block_list::v1::client::BlockedPlayerAddedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BlockedPlayerAddedNotification_descriptor_;
  metadata.reflection = BlockedPlayerAddedNotification_reflection_;
  return metadata;
}
