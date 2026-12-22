// bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::GetMetadata, as protoc wrote it in block_list_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace block_list {
namespace v1 {
namespace client {
extern const ::google::protobuf::Descriptor* UnblockPlayerAssignment_descriptor_;   // 0x0000000141F672A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnblockPlayerAssignment_reflection_;   // 0x0000000141F67268
void protobuf_AssignDescriptorsOnce();   // 0x0000000141228F10
}  // namespace client
}  // namespace v1
}  // namespace block_list
}  // namespace protocol
}  // namespace bgs

// 0x000000014122ABA0
::google::protobuf::Metadata bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UnblockPlayerAssignment_descriptor_;
  metadata.reflection = UnblockPlayerAssignment_reflection_;
  return metadata;
}
