// bgs::protocol::presence::v1::Field::GetMetadata, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* Field_descriptor_;   // 0x0000000141F664D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Field_reflection_;   // 0x0000000141F66518
void protobuf_AssignDescriptorsOnce();   // 0x00000001411926F0
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x00000001411945F0
::google::protobuf::Metadata bgs::protocol::presence::v1::Field::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Field_descriptor_;
  metadata.reflection = Field_reflection_;
  return metadata;
}
