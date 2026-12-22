// Blizzard::Telemetry::Fenway::Client::UISettings::GetMetadata, as protoc wrote it in settings_game_ui.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_ui.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* UISettings_descriptor_;   // 0x0000000141EF8580
extern const ::google::protobuf::internal::GeneratedMessageReflection* UISettings_reflection_;   // 0x0000000141EF8578
void protobuf_AssignDescriptorsOnce();   // 0x0000000140751F40
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140752C10
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::UISettings::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UISettings_descriptor_;
  metadata.reflection = UISettings_reflection_;
  return metadata;
}
