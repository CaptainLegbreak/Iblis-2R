// bgs::protocol::Address::GetMetadata, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* Address_descriptor_;   // 0x0000000141E785A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Address_reflection_;   // 0x0000000141E785C8
void protobuf_AssignDescriptorsOnce();   // 0x00000001411E5580
}  // namespace protocol
}  // namespace bgs

// 0x00000001411E63D0
::google::protobuf::Metadata bgs::protocol::Address::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Address_descriptor_;
  metadata.reflection = Address_reflection_;
  return metadata;
}
