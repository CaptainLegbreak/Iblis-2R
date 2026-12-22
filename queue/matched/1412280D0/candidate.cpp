// bgs::protocol::TitleIconContentHandle::GetMetadata, as protoc wrote it in content_handle_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* TitleIconContentHandle_descriptor_;   // 0x0000000141F67240
extern const ::google::protobuf::internal::GeneratedMessageReflection* TitleIconContentHandle_reflection_;   // 0x0000000141F67258
void protobuf_AssignDescriptorsOnce();   // 0x0000000141226970
}  // namespace protocol
}  // namespace bgs

// 0x00000001412280D0
::google::protobuf::Metadata bgs::protocol::TitleIconContentHandle::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = TitleIconContentHandle_descriptor_;
  metadata.reflection = TitleIconContentHandle_reflection_;
  return metadata;
}
