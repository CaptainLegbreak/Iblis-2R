// bgs::protocol::resources::v1::ContentHandleRequest::GetMetadata, as protoc wrote it in resource_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/resource_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace resources {
namespace v1 {
extern const ::google::protobuf::Descriptor* ContentHandleRequest_descriptor_;   // 0x0000000141F67220
extern const ::google::protobuf::internal::GeneratedMessageReflection* ContentHandleRequest_reflection_;   // 0x0000000141F67230
void protobuf_AssignDescriptorsOnce();   // 0x0000000141223850
}  // namespace v1
}  // namespace resources
}  // namespace protocol
}  // namespace bgs

// 0x00000001412244D0
::google::protobuf::Metadata bgs::protocol::resources::v1::ContentHandleRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ContentHandleRequest_descriptor_;
  metadata.reflection = ContentHandleRequest_reflection_;
  return metadata;
}
