// bgs::protocol::Header::GetMetadata, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* Header_descriptor_;   // 0x0000000141E78560
extern const ::google::protobuf::internal::GeneratedMessageReflection* Header_reflection_;   // 0x0000000141E785D8
void protobuf_AssignDescriptorsOnce();   // 0x00000001411E5580
}  // namespace protocol
}  // namespace bgs

// 0x00000001411EB700
::google::protobuf::Metadata bgs::protocol::Header::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Header_descriptor_;
  metadata.reflection = Header_reflection_;
  return metadata;
}
