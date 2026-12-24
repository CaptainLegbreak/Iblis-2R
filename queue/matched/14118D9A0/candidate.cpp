// bgs::protocol::account::v1::GetSignedAccountStateResponse::GetMetadata, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetSignedAccountStateResponse_descriptor_;   // 0x0000000141E77E90
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSignedAccountStateResponse_reflection_;   // 0x0000000141E77E60
void protobuf_AssignDescriptorsOnce();   // 0x0000000141188530
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x000000014118D9A0
::google::protobuf::Metadata bgs::protocol::account::v1::GetSignedAccountStateResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetSignedAccountStateResponse_descriptor_;
  metadata.reflection = GetSignedAccountStateResponse_reflection_;
  return metadata;
}
