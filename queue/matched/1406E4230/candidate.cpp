// Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::GetMetadata, as protoc wrote it in settings_game_online_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_online_creation.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* OnlineGameCreationSettings_descriptor_;   // 0x0000000141E09328
extern const ::google::protobuf::internal::GeneratedMessageReflection* OnlineGameCreationSettings_reflection_;   // 0x0000000141E09338
void protobuf_AssignDescriptorsOnce();   // 0x00000001406E31A0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406E4230
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = OnlineGameCreationSettings_descriptor_;
  metadata.reflection = OnlineGameCreationSettings_reflection_;
  return metadata;
}
