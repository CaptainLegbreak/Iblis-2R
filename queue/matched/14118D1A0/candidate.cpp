// bgs::protocol::account::v1::GetAccountStateResponse::GetMetadata, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetAccountStateResponse_descriptor_;   // 0x0000000141E77EB0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountStateResponse_reflection_;   // 0x0000000141E77D48
void protobuf_AssignDescriptorsOnce();   // 0x0000000141188530
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x000000014118D1A0
::google::protobuf::Metadata bgs::protocol::account::v1::GetAccountStateResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetAccountStateResponse_descriptor_;
  metadata.reflection = GetAccountStateResponse_reflection_;
  return metadata;
}
