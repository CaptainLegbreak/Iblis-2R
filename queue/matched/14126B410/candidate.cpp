// bgs::protocol::ProcessId::GetMetadata, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* ProcessId_descriptor_;   // 0x0000000141F677E8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ProcessId_reflection_;   // 0x0000000141F677F0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141269F20
}  // namespace protocol
}  // namespace bgs

// 0x000000014126B410
::google::protobuf::Metadata bgs::protocol::ProcessId::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ProcessId_descriptor_;
  metadata.reflection = ProcessId_reflection_;
  return metadata;
}
