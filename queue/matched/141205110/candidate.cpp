// bgs::protocol::whisper::v1::WhisperView::GetMetadata, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
extern const ::google::protobuf::Descriptor* WhisperView_descriptor_;   // 0x0000000141F66F40
extern const ::google::protobuf::internal::GeneratedMessageReflection* WhisperView_reflection_;   // 0x0000000141F66F30
void protobuf_AssignDescriptorsOnce();   // 0x0000000141202990
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

// 0x0000000141205110
::google::protobuf::Metadata bgs::protocol::whisper::v1::WhisperView::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = WhisperView_descriptor_;
  metadata.reflection = WhisperView_reflection_;
  return metadata;
}
