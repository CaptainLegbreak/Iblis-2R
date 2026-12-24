// bgs::protocol::block_list::v1::client::UnblockPlayerRequest::GetMetadata, as protoc wrote it in block_list_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace block_list {
namespace v1 {
namespace client {
extern const ::google::protobuf::Descriptor* UnblockPlayerRequest_descriptor_;   // 0x0000000141E78058
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnblockPlayerRequest_reflection_;   // 0x0000000141E780A0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411A7360
}  // namespace client
}  // namespace v1
}  // namespace block_list
}  // namespace protocol
}  // namespace bgs

// 0x00000001411A9D90
::google::protobuf::Metadata bgs::protocol::block_list::v1::client::UnblockPlayerRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UnblockPlayerRequest_descriptor_;
  metadata.reflection = UnblockPlayerRequest_reflection_;
  return metadata;
}
