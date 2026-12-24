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
extern const ::google::protobuf::Descriptor* UnblockPlayerAssignment_descriptor_;   // 0x0000000141E78030
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnblockPlayerAssignment_reflection_;   // 0x0000000141E77FF8
void protobuf_AssignDescriptorsOnce();   // 0x00000001411A46A0
}  // namespace client
}  // namespace v1
}  // namespace block_list
}  // namespace protocol
}  // namespace bgs

// 0x00000001411A6330
::google::protobuf::Metadata bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UnblockPlayerAssignment_descriptor_;
  metadata.reflection = UnblockPlayerAssignment_reflection_;
  return metadata;
}
