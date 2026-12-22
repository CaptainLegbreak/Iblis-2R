// bgs::protocol::whisper::v1::GetWhisperMessagesResponse::GetMetadata, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
extern const ::google::protobuf::Descriptor* GetWhisperMessagesResponse_descriptor_;   // 0x0000000141F67660
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetWhisperMessagesResponse_reflection_;   // 0x0000000141F676C0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141258000
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

// 0x000000014125CFB0
::google::protobuf::Metadata bgs::protocol::whisper::v1::GetWhisperMessagesResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetWhisperMessagesResponse_descriptor_;
  metadata.reflection = GetWhisperMessagesResponse_reflection_;
  return metadata;
}
