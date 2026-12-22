// Blizzard::Telemetry::Fenway::Client::AudioSettings::GetMetadata, as protoc wrote it in settings_game_audio.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_audio.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* AudioSettings_descriptor_;   // 0x0000000141EF8510
extern const ::google::protobuf::internal::GeneratedMessageReflection* AudioSettings_reflection_;   // 0x0000000141EF8508
void protobuf_AssignDescriptorsOnce();   // 0x0000000140749DE0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014074C020
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::AudioSettings::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AudioSettings_descriptor_;
  metadata.reflection = AudioSettings_reflection_;
  return metadata;
}
