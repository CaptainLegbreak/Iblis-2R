// bgs::protocol::BGSMessageOptions::GetMetadata, as protoc wrote it in message_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/message_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* BGSMessageOptions_descriptor_;   // 0x0000000141F67B98
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSMessageOptions_reflection_;   // 0x0000000141F67BA0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141296610
}  // namespace protocol
}  // namespace bgs

// 0x0000000141296D40
::google::protobuf::Metadata bgs::protocol::BGSMessageOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BGSMessageOptions_descriptor_;
  metadata.reflection = BGSMessageOptions_reflection_;
  return metadata;
}
