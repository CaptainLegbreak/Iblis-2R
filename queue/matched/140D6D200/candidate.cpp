// Blizzard::Telemetry::Fenway::Client::CharacterCreated::GetMetadata, as protoc wrote it in frontend_character_created.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "frontend_character_created.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* CharacterCreated_descriptor_;   // 0x0000000141F64CD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* CharacterCreated_reflection_;   // 0x0000000141F64CC8
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D6C410
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D6D200
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::CharacterCreated::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = CharacterCreated_descriptor_;
  metadata.reflection = CharacterCreated_reflection_;
  return metadata;
}
