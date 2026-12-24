// bgs::protocol::EmbedHTML::GetMetadata, as protoc wrote it in embed_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* EmbedHTML_descriptor_;   // 0x0000000141E78AE8
extern const ::google::protobuf::internal::GeneratedMessageReflection* EmbedHTML_reflection_;   // 0x0000000141E78AB8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141223930
}  // namespace protocol
}  // namespace bgs

// 0x0000000141225380
::google::protobuf::Metadata bgs::protocol::EmbedHTML::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = EmbedHTML_descriptor_;
  metadata.reflection = EmbedHTML_reflection_;
  return metadata;
}
