// bgs::protocol::account::v1::ResolveAccountRequest::GetMetadata, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* ResolveAccountRequest_descriptor_;   // 0x0000000141F67038
extern const ::google::protobuf::internal::GeneratedMessageReflection* ResolveAccountRequest_reflection_;   // 0x0000000141F66FC8
void protobuf_AssignDescriptorsOnce();   // 0x000000014120CD70
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x000000014120F110
::google::protobuf::Metadata bgs::protocol::account::v1::ResolveAccountRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ResolveAccountRequest_descriptor_;
  metadata.reflection = ResolveAccountRequest_reflection_;
  return metadata;
}
