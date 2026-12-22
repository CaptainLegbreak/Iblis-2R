// bgs::protocol::session::v1::GetSignedSessionStateResponse::GetMetadata, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetSignedSessionStateResponse_descriptor_;   // 0x0000000141F667D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSignedSessionStateResponse_reflection_;   // 0x0000000141F66900
void protobuf_AssignDescriptorsOnce();   // 0x00000001411B5FD0
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x00000001411BD280
::google::protobuf::Metadata bgs::protocol::session::v1::GetSignedSessionStateResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetSignedSessionStateResponse_descriptor_;
  metadata.reflection = GetSignedSessionStateResponse_reflection_;
  return metadata;
}
