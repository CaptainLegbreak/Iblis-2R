// bgs::protocol::whisper::v1::AdvanceClearTimeNotification::GetMetadata, as protoc wrote it in whisper_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
extern const ::google::protobuf::Descriptor* AdvanceClearTimeNotification_descriptor_;   // 0x0000000141F66EF0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AdvanceClearTimeNotification_reflection_;   // 0x0000000141F66EE8
void protobuf_AssignDescriptorsOnce();   // 0x00000001411FEC50
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

// 0x0000000141202310
::google::protobuf::Metadata bgs::protocol::whisper::v1::AdvanceClearTimeNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AdvanceClearTimeNotification_descriptor_;
  metadata.reflection = AdvanceClearTimeNotification_reflection_;
  return metadata;
}
