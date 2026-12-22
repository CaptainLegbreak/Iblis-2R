// bgs::protocol::account::v1::GameAccountList::GetMetadata, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* GameAccountList_descriptor_;   // 0x0000000141F66260
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountList_reflection_;   // 0x0000000141F664A8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141173000
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x00000001411858C0
::google::protobuf::Metadata bgs::protocol::account::v1::GameAccountList::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameAccountList_descriptor_;
  metadata.reflection = GameAccountList_reflection_;
  return metadata;
}
