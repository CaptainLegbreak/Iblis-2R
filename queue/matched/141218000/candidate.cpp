// bgs::protocol::account::v1::GetAccountInfoResponse::GetMetadata, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetAccountInfoResponse_descriptor_;   // 0x0000000141F66FC0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountInfoResponse_reflection_;   // 0x0000000141F670F8
void protobuf_AssignDescriptorsOnce();   // 0x000000014120CD70
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x0000000141218000
::google::protobuf::Metadata bgs::protocol::account::v1::GetAccountInfoResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetAccountInfoResponse_descriptor_;
  metadata.reflection = GetAccountInfoResponse_reflection_;
  return metadata;
}
