// Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::GetMetadata, as protoc wrote it in client_settings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_settings_updated.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* SettingsUpdated_SettingOption_descriptor_;   // 0x0000000141E08FA0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SettingsUpdated_SettingOption_reflection_;   // 0x0000000141E08FB0
void protobuf_AssignDescriptorsOnce();   // 0x00000001406AD330
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406AE4C0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SettingsUpdated_SettingOption_descriptor_;
  metadata.reflection = SettingsUpdated_SettingOption_reflection_;
  return metadata;
}
