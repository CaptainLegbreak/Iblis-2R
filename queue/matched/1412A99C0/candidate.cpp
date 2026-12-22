// bgs::protocol::Provider::GetMetadata, as protoc wrote it in embed_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* Provider_descriptor_;   // 0x0000000141F67D30
extern const ::google::protobuf::internal::GeneratedMessageReflection* Provider_reflection_;   // 0x0000000141F67D40
void protobuf_AssignDescriptorsOnce();   // 0x00000001412A8480
}  // namespace protocol
}  // namespace bgs

// 0x00000001412A99C0
::google::protobuf::Metadata bgs::protocol::Provider::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Provider_descriptor_;
  metadata.reflection = Provider_reflection_;
  return metadata;
}
