// bgs::protocol::account::v1::AccountState::GetMetadata, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* AccountState_descriptor_;   // 0x0000000141F663A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountState_reflection_;   // 0x0000000141F662E8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141173000
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x0000000141187670
::google::protobuf::Metadata bgs::protocol::account::v1::AccountState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AccountState_descriptor_;
  metadata.reflection = AccountState_reflection_;
  return metadata;
}
