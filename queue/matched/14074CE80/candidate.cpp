// Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::GetMetadata, as protoc wrote it in settings_game_global_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_global_creation.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* GlobalGameCreationSettings_descriptor_;   // 0x0000000141EF8528
extern const ::google::protobuf::internal::GeneratedMessageReflection* GlobalGameCreationSettings_reflection_;   // 0x0000000141EF8518
void protobuf_AssignDescriptorsOnce();   // 0x000000014074C2B0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014074CE80
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GlobalGameCreationSettings_descriptor_;
  metadata.reflection = GlobalGameCreationSettings_reflection_;
  return metadata;
}
