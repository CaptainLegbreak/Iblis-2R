// bgs::protocol::whisper::v1::GetWhisperMessagesRequest::GetMetadata, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetWhisperMessagesRequest_descriptor_;   // 0x0000000141F67640
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetWhisperMessagesRequest_reflection_;   // 0x0000000141F67658
void protobuf_AssignDescriptorsOnce();   // 0x0000000141258000
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

// 0x000000014125CA40
::google::protobuf::Metadata bgs::protocol::whisper::v1::GetWhisperMessagesRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetWhisperMessagesRequest_descriptor_;
  metadata.reflection = GetWhisperMessagesRequest_reflection_;
  return metadata;
}
