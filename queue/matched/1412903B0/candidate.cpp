// bgs::protocol::BGSFieldOptions::GetMetadata, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* BGSFieldOptions_descriptor_;   // 0x0000000141F67B10
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSFieldOptions_reflection_;   // 0x0000000141F67AF8
void protobuf_AssignDescriptorsOnce();   // 0x000000014128EA00
}  // namespace protocol
}  // namespace bgs

// 0x00000001412903B0
::google::protobuf::Metadata bgs::protocol::BGSFieldOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BGSFieldOptions_descriptor_;
  metadata.reflection = BGSFieldOptions_reflection_;
  return metadata;
}
