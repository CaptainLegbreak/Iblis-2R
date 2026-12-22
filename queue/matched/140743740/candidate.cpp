// Blizzard::Telemetry::Fenway::Client::CharacterConverted::GetMetadata, as protoc wrote it in frontend_character_converted.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "frontend_character_converted.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* CharacterConverted_descriptor_;   // 0x0000000141EF8488
extern const ::google::protobuf::internal::GeneratedMessageReflection* CharacterConverted_reflection_;   // 0x0000000141EF8480
void protobuf_AssignDescriptorsOnce();   // 0x0000000140742870
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140743740
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::CharacterConverted::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = CharacterConverted_descriptor_;
  metadata.reflection = CharacterConverted_reflection_;
  return metadata;
}
