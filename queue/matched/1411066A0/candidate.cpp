// bgs::protocol::account::v1::IgrAddress::GetMetadata, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* IgrAddress_descriptor_;   // 0x0000000141E77100
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgrAddress_reflection_;   // 0x0000000141E770E8
void protobuf_AssignDescriptorsOnce();   // 0x00000001410EEB50
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x00000001411066A0
::google::protobuf::Metadata bgs::protocol::account::v1::IgrAddress::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = IgrAddress_descriptor_;
  metadata.reflection = IgrAddress_reflection_;
  return metadata;
}
