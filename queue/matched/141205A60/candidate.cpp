// bgs::protocol::whisper::v1::SendOptions::GetMetadata, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
extern const ::google::protobuf::Descriptor* SendOptions_descriptor_;   // 0x0000000141F66F20
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendOptions_reflection_;   // 0x0000000141F66F38
void protobuf_AssignDescriptorsOnce();   // 0x0000000141202990
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

// 0x0000000141205A60
::google::protobuf::Metadata bgs::protocol::whisper::v1::SendOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SendOptions_descriptor_;
  metadata.reflection = SendOptions_reflection_;
  return metadata;
}
