// bgs::protocol::Header::GetMetadata, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* Header_descriptor_;   // 0x0000000141F677D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* Header_reflection_;   // 0x0000000141F67848
void protobuf_AssignDescriptorsOnce();   // 0x0000000141269F20
}  // namespace protocol
}  // namespace bgs

// 0x00000001412700A0
::google::protobuf::Metadata bgs::protocol::Header::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Header_descriptor_;
  metadata.reflection = Header_reflection_;
  return metadata;
}
