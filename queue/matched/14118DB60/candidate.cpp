// bgs::protocol::account::v1::AccountPlatformRestrictionInfo::GetMetadata, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* AccountPlatformRestrictionInfo_descriptor_;   // 0x0000000141F663C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountPlatformRestrictionInfo_reflection_;   // 0x0000000141F662C8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141173000
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x000000014118DB60
::google::protobuf::Metadata bgs::protocol::account::v1::AccountPlatformRestrictionInfo::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AccountPlatformRestrictionInfo_descriptor_;
  metadata.reflection = AccountPlatformRestrictionInfo_reflection_;
  return metadata;
}
