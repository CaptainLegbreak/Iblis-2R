// Blizzard::Telemetry::Fenway::Client::GameplaySettings::GetMetadata, as protoc wrote it in settings_game_gameplay.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_gameplay.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* GameplaySettings_descriptor_;   // 0x0000000141E09390
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameplaySettings_reflection_;   // 0x0000000141E09398
void protobuf_AssignDescriptorsOnce();   // 0x00000001406E7440
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406E8080
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::GameplaySettings::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameplaySettings_descriptor_;
  metadata.reflection = GameplaySettings_reflection_;
  return metadata;
}
