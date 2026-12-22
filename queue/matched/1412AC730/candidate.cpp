// bgs::protocol::account::v2::Identity::GetMetadata, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/account_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v2 {
extern const ::google::protobuf::Descriptor* Identity_descriptor_;   // 0x0000000141F67D68
extern const ::google::protobuf::internal::GeneratedMessageReflection* Identity_reflection_;   // 0x0000000141F67D70
void protobuf_AssignDescriptorsOnce();   // 0x00000001412ABBA0
}  // namespace v2
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x00000001412AC730
::google::protobuf::Metadata bgs::protocol::account::v2::Identity::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Identity_descriptor_;
  metadata.reflection = Identity_reflection_;
  return metadata;
}
