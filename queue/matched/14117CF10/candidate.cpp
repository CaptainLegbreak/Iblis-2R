// bgs::protocol::whisper::v1::AdvanceViewTimeNotification::GetMetadata, as protoc wrote it in whisper_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
extern const ::google::protobuf::Descriptor* AdvanceViewTimeNotification_descriptor_;   // 0x0000000141E77C40
extern const ::google::protobuf::internal::GeneratedMessageReflection* AdvanceViewTimeNotification_reflection_;   // 0x0000000141E77C88
void protobuf_AssignDescriptorsOnce();   // 0x000000014117A410
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

// 0x000000014117CF10
::google::protobuf::Metadata bgs::protocol::whisper::v1::AdvanceViewTimeNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AdvanceViewTimeNotification_descriptor_;
  metadata.reflection = AdvanceViewTimeNotification_reflection_;
  return metadata;
}
