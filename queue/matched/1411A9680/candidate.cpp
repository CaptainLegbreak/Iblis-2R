// bgs::protocol::block_list::v1::client::BlockPlayerRequest::GetMetadata, as protoc wrote it in block_list_service.pb.cc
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
extern const ::google::protobuf::Descriptor* BlockPlayerRequest_descriptor_;   // 0x0000000141E78070
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockPlayerRequest_reflection_;   // 0x0000000141E78088
void protobuf_AssignDescriptorsOnce();   // 0x00000001411A7360
}  // namespace client
}  // namespace v1
}  // namespace block_list
}  // namespace protocol
}  // namespace bgs

// 0x00000001411A9680
::google::protobuf::Metadata bgs::protocol::block_list::v1::client::BlockPlayerRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BlockPlayerRequest_descriptor_;
  metadata.reflection = BlockPlayerRequest_reflection_;
  return metadata;
}
