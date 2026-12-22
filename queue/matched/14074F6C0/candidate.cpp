// Blizzard::Telemetry::Fenway::Client::GraphicsSettings::GetMetadata, as protoc wrote it in settings_game_graphics.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_graphics.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* GraphicsSettings_descriptor_;   // 0x0000000141EF8540
extern const ::google::protobuf::internal::GeneratedMessageReflection* GraphicsSettings_reflection_;   // 0x0000000141EF8530
void protobuf_AssignDescriptorsOnce();   // 0x000000014074D110
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014074F6C0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::GraphicsSettings::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GraphicsSettings_descriptor_;
  metadata.reflection = GraphicsSettings_reflection_;
  return metadata;
}
