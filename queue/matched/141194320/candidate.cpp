// bgs::protocol::account::v1::GetAccountPlatformRestrictionsResponse::GetMetadata, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetAccountPlatformRestrictionsResponse_descriptor_;   // 0x0000000141E77E18
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountPlatformRestrictionsResponse_reflection_;   // 0x0000000141E77DF8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141188530
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x0000000141194320
::google::protobuf::Metadata bgs::protocol::account::v1::GetAccountPlatformRestrictionsResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetAccountPlatformRestrictionsResponse_descriptor_;
  metadata.reflection = GetAccountPlatformRestrictionsResponse_reflection_;
  return metadata;
}
