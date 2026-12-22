// bgs::protocol::resources::v1::GetTitleIconsRequest::GetMetadata, as protoc wrote it in resource_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/resource_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace resources {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetTitleIconsRequest_descriptor_;   // 0x0000000141F67210
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetTitleIconsRequest_reflection_;   // 0x0000000141F67208
void protobuf_AssignDescriptorsOnce();   // 0x0000000141223850
}  // namespace v1
}  // namespace resources
}  // namespace protocol
}  // namespace bgs

// 0x0000000141224E40
::google::protobuf::Metadata bgs::protocol::resources::v1::GetTitleIconsRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetTitleIconsRequest_descriptor_;
  metadata.reflection = GetTitleIconsRequest_reflection_;
  return metadata;
}
