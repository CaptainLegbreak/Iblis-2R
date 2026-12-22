// bgs::protocol::block_list::v1::client::GetStateResponse::GetMetadata, as protoc wrote it in block_list_service.pb.cc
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
extern const ::google::protobuf::Descriptor* GetStateResponse_descriptor_;   // 0x0000000141F67320
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateResponse_reflection_;   // 0x0000000141F672D8
void protobuf_AssignDescriptorsOnce();   // 0x000000014122BBD0
}  // namespace client
}  // namespace v1
}  // namespace block_list
}  // namespace protocol
}  // namespace bgs

// 0x000000014122D720
::google::protobuf::Metadata bgs::protocol::block_list::v1::client::GetStateResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetStateResponse_descriptor_;
  metadata.reflection = GetStateResponse_reflection_;
  return metadata;
}
