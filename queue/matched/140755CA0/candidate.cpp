// Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::GetMetadata, as protoc wrote it in settings_game_accessibility.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_accessibility.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* AccessibilitySettings_descriptor_;   // 0x0000000141EF85C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccessibilitySettings_reflection_;   // 0x0000000141EF85C0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140754EF0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140755CA0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AccessibilitySettings_descriptor_;
  metadata.reflection = AccessibilitySettings_reflection_;
  return metadata;
}
