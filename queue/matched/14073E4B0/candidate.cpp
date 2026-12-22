// Blizzard::Telemetry::Fenway::Client::CharacterDetails::GetMetadata, as protoc wrote it in common_character_details.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_character_details.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* CharacterDetails_descriptor_;   // 0x0000000141EF8420
extern const ::google::protobuf::internal::GeneratedMessageReflection* CharacterDetails_reflection_;   // 0x0000000141EF8428
void protobuf_AssignDescriptorsOnce();   // 0x000000014073D2E0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014073E4B0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::CharacterDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = CharacterDetails_descriptor_;
  metadata.reflection = CharacterDetails_reflection_;
  return metadata;
}
