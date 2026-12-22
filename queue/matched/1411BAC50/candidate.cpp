// bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::GetMetadata, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetSessionStateByBenefactorRequest_descriptor_;   // 0x0000000141F66888
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSessionStateByBenefactorRequest_reflection_;   // 0x0000000141F667C0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411B5FD0
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x00000001411BAC50
::google::protobuf::Metadata bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetSessionStateByBenefactorRequest_descriptor_;
  metadata.reflection = GetSessionStateByBenefactorRequest_reflection_;
  return metadata;
}
