// bgs::protocol::connection::v1::BindRequest::GetMetadata, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace connection {
namespace v1 {
extern const ::google::protobuf::Descriptor* BindRequest_descriptor_;   // 0x0000000141F67878
extern const ::google::protobuf::internal::GeneratedMessageReflection* BindRequest_reflection_;   // 0x0000000141F67868
void protobuf_AssignDescriptorsOnce();   // 0x0000000141272A10
}  // namespace v1
}  // namespace connection
}  // namespace protocol
}  // namespace bgs

// 0x00000001412775A0
::google::protobuf::Metadata bgs::protocol::connection::v1::BindRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BindRequest_descriptor_;
  metadata.reflection = BindRequest_reflection_;
  return metadata;
}
