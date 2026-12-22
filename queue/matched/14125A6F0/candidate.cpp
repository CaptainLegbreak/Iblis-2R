// bgs::protocol::whisper::v1::SendWhisperRequest::GetMetadata, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
extern const ::google::protobuf::Descriptor* SendWhisperRequest_descriptor_;   // 0x0000000141F67690
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendWhisperRequest_reflection_;   // 0x0000000141F67680
void protobuf_AssignDescriptorsOnce();   // 0x0000000141258000
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

// 0x000000014125A6F0
::google::protobuf::Metadata bgs::protocol::whisper::v1::SendWhisperRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SendWhisperRequest_descriptor_;
  metadata.reflection = SendWhisperRequest_reflection_;
  return metadata;
}
