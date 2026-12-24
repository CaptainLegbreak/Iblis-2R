// bgs::protocol::VoiceCredentials::GetMetadata, as protoc wrote it in voice_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/voice_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* VoiceCredentials_descriptor_;   // 0x0000000141E78A90
extern const ::google::protobuf::internal::GeneratedMessageReflection* VoiceCredentials_reflection_;   // 0x0000000141E78A98
void protobuf_AssignDescriptorsOnce();   // 0x0000000141222160
}  // namespace protocol
}  // namespace bgs

// 0x0000000141223210
::google::protobuf::Metadata bgs::protocol::VoiceCredentials::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = VoiceCredentials_descriptor_;
  metadata.reflection = VoiceCredentials_reflection_;
  return metadata;
}
