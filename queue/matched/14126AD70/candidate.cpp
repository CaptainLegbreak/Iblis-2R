// bgs::protocol::Address::GetMetadata, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* Address_descriptor_;   // 0x0000000141F67818
extern const ::google::protobuf::internal::GeneratedMessageReflection* Address_reflection_;   // 0x0000000141F67838
void protobuf_AssignDescriptorsOnce();   // 0x0000000141269F20
}  // namespace protocol
}  // namespace bgs

// 0x000000014126AD70
::google::protobuf::Metadata bgs::protocol::Address::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Address_descriptor_;
  metadata.reflection = Address_reflection_;
  return metadata;
}
