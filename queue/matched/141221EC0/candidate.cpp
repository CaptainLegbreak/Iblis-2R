// bgs::protocol::MessageId::GetMetadata, as protoc wrote it in message_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/message_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* MessageId_descriptor_;   // 0x0000000141E78A78
extern const ::google::protobuf::internal::GeneratedMessageReflection* MessageId_reflection_;   // 0x0000000141E78A88
void protobuf_AssignDescriptorsOnce();   // 0x0000000141221740
}  // namespace protocol
}  // namespace bgs

// 0x0000000141221EC0
::google::protobuf::Metadata bgs::protocol::MessageId::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = MessageId_descriptor_;
  metadata.reflection = MessageId_reflection_;
  return metadata;
}
