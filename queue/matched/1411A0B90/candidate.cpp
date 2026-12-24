// bgs::protocol::resources::v1::GetTitleIconsResponse::GetMetadata, as protoc wrote it in resource_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/resource_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace resources {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetTitleIconsResponse_descriptor_;   // 0x0000000141E77F90
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetTitleIconsResponse_reflection_;   // 0x0000000141E77FB8
void protobuf_AssignDescriptorsOnce();   // 0x000000014119EFE0
}  // namespace v1
}  // namespace resources
}  // namespace protocol
}  // namespace bgs

// 0x00000001411A0B90
::google::protobuf::Metadata bgs::protocol::resources::v1::GetTitleIconsResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetTitleIconsResponse_descriptor_;
  metadata.reflection = GetTitleIconsResponse_reflection_;
  return metadata;
}
