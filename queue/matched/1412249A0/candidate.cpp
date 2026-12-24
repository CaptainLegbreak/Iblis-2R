// bgs::protocol::EmbedImage::GetMetadata, as protoc wrote it in embed_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* EmbedImage_descriptor_;   // 0x0000000141E78AA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* EmbedImage_reflection_;   // 0x0000000141E78AD8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141223930
}  // namespace protocol
}  // namespace bgs

// 0x00000001412249A0
::google::protobuf::Metadata bgs::protocol::EmbedImage::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = EmbedImage_descriptor_;
  metadata.reflection = EmbedImage_reflection_;
  return metadata;
}
