// bgs::protocol::whisper::v1::Whisper::GetMetadata, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
extern const ::google::protobuf::Descriptor* Whisper_descriptor_;   // 0x0000000141E77CA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Whisper_reflection_;   // 0x0000000141E77CB8
void protobuf_AssignDescriptorsOnce();   // 0x000000014117E150
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

// 0x000000014117FD60
::google::protobuf::Metadata bgs::protocol::whisper::v1::Whisper::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Whisper_descriptor_;
  metadata.reflection = Whisper_reflection_;
  return metadata;
}
