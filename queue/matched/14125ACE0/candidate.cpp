// bgs::protocol::whisper::v1::SendWhisperResponse::GetMetadata, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
extern const ::google::protobuf::Descriptor* SendWhisperResponse_descriptor_;   // 0x0000000141F67628
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendWhisperResponse_reflection_;   // 0x0000000141F67630
void protobuf_AssignDescriptorsOnce();   // 0x0000000141258000
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

// 0x000000014125ACE0
::google::protobuf::Metadata bgs::protocol::whisper::v1::SendWhisperResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SendWhisperResponse_descriptor_;
  metadata.reflection = SendWhisperResponse_reflection_;
  return metadata;
}
