// bgs::protocol::connection::v1::DisconnectRequest::GetMetadata, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace connection {
namespace v1 {
extern const ::google::protobuf::Descriptor* DisconnectRequest_descriptor_;   // 0x0000000141E78628
extern const ::google::protobuf::internal::GeneratedMessageReflection* DisconnectRequest_reflection_;   // 0x0000000141E78630
void protobuf_AssignDescriptorsOnce();   // 0x00000001411EE070
}  // namespace v1
}  // namespace connection
}  // namespace protocol
}  // namespace bgs

// 0x00000001411F4530
::google::protobuf::Metadata bgs::protocol::connection::v1::DisconnectRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = DisconnectRequest_descriptor_;
  metadata.reflection = DisconnectRequest_reflection_;
  return metadata;
}
