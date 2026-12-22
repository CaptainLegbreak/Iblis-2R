// bgs::protocol::session::v1::DestroySessionRequest::GetMetadata, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* DestroySessionRequest_descriptor_;   // 0x0000000141F667C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* DestroySessionRequest_reflection_;   // 0x0000000141F66868
void protobuf_AssignDescriptorsOnce();   // 0x00000001411B5FD0
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x00000001411BA390
::google::protobuf::Metadata bgs::protocol::session::v1::DestroySessionRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = DestroySessionRequest_descriptor_;
  metadata.reflection = DestroySessionRequest_reflection_;
  return metadata;
}
