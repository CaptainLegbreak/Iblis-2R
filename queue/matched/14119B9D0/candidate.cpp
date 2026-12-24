// bgs::protocol::presence::v1::QueryRequest::GetMetadata, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* QueryRequest_descriptor_;   // 0x0000000141E77F30
extern const ::google::protobuf::internal::GeneratedMessageReflection* QueryRequest_reflection_;   // 0x0000000141E77F40
void protobuf_AssignDescriptorsOnce();   // 0x0000000141198700
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x000000014119B9D0
::google::protobuf::Metadata bgs::protocol::presence::v1::QueryRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = QueryRequest_descriptor_;
  metadata.reflection = QueryRequest_reflection_;
  return metadata;
}
