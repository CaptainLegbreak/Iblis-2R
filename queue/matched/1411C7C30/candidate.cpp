// bgs::protocol::v2::Variant::GetMetadata, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/attribute_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace v2 {
extern const ::google::protobuf::Descriptor* Variant_descriptor_;   // 0x0000000141F669B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Variant_reflection_;   // 0x0000000141F669A8
void protobuf_AssignDescriptorsOnce();   // 0x00000001411C6820
}  // namespace v2
}  // namespace protocol
}  // namespace bgs

// 0x00000001411C7C30
::google::protobuf::Metadata bgs::protocol::v2::Variant::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Variant_descriptor_;
  metadata.reflection = Variant_reflection_;
  return metadata;
}
