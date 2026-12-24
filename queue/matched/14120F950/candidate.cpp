// bgs::protocol::EntityIdRestriction::GetMetadata, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* EntityIdRestriction_descriptor_;   // 0x0000000141E788B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* EntityIdRestriction_reflection_;   // 0x0000000141E788A8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141209EB0
}  // namespace protocol
}  // namespace bgs

// 0x000000014120F950
::google::protobuf::Metadata bgs::protocol::EntityIdRestriction::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = EntityIdRestriction_descriptor_;
  metadata.reflection = EntityIdRestriction_reflection_;
  return metadata;
}
