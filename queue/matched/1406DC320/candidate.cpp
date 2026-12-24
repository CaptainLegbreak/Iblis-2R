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
extern const ::google::protobuf::Descriptor* AudioSettings_descriptor_;   // 0x0000000141E092A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AudioSettings_reflection_;   // 0x0000000141E092A0
void protobuf_AssignDescriptorsOnce();   // 0x00000001406DA0E0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406DC320
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::AudioSettings::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AudioSettings_descriptor_;
  metadata.reflection = AudioSettings_reflection_;
  return metadata;
}
