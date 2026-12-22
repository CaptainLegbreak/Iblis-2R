// bgs::protocol::FloatRange::GetMetadata, as protoc wrote it in range.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/range.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* FloatRange_descriptor_;   // 0x0000000141F67F20
extern const ::google::protobuf::internal::GeneratedMessageReflection* FloatRange_reflection_;   // 0x0000000141F67F00
void protobuf_AssignDescriptorsOnce();   // 0x00000001412C2D30
}  // namespace protocol
}  // namespace bgs

// 0x00000001412C3D10
::google::protobuf::Metadata bgs::protocol::FloatRange::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = FloatRange_descriptor_;
  metadata.reflection = FloatRange_reflection_;
  return metadata;
}
