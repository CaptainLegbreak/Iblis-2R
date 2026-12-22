// bgs::protocol::account::v1::AccountStateNotification::GetMetadata, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* AccountStateNotification_descriptor_;   // 0x0000000141F67098
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountStateNotification_reflection_;   // 0x0000000141F67150
void protobuf_AssignDescriptorsOnce();   // 0x000000014120CD70
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x00000001412194A0
::google::protobuf::Metadata bgs::protocol::account::v1::AccountStateNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AccountStateNotification_descriptor_;
  metadata.reflection = AccountStateNotification_reflection_;
  return metadata;
}
