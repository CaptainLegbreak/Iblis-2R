// bgs::protocol::session::v1::GetSessionStateResponse::GetMetadata, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetSessionStateResponse_descriptor_;   // 0x0000000141E775B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSessionStateResponse_reflection_;   // 0x0000000141E775D0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141131910
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x0000000141138340
::google::protobuf::Metadata bgs::protocol::session::v1::GetSessionStateResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetSessionStateResponse_descriptor_;
  metadata.reflection = GetSessionStateResponse_reflection_;
  return metadata;
}
