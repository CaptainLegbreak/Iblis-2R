// bgs::protocol::account::v1::GameAccountStateTagged::GetMetadata, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* GameAccountStateTagged_descriptor_;   // 0x0000000141E770B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountStateTagged_reflection_;   // 0x0000000141E77220
void protobuf_AssignDescriptorsOnce();   // 0x00000001410EEB50
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x0000000141104F10
::google::protobuf::Metadata bgs::protocol::account::v1::GameAccountStateTagged::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameAccountStateTagged_descriptor_;
  metadata.reflection = GameAccountStateTagged_reflection_;
  return metadata;
}
