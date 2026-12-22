// bgs::protocol::EmbedImage::GetMetadata, as protoc wrote it in embed_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* EmbedImage_descriptor_;   // 0x0000000141F67D18
extern const ::google::protobuf::internal::GeneratedMessageReflection* EmbedImage_reflection_;   // 0x0000000141F67D48
void protobuf_AssignDescriptorsOnce();   // 0x00000001412A8480
}  // namespace protocol
}  // namespace bgs

// 0x00000001412A94F0
::google::protobuf::Metadata bgs::protocol::EmbedImage::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = EmbedImage_descriptor_;
  metadata.reflection = EmbedImage_reflection_;
  return metadata;
}
