// Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged::GetMetadata, as protoc wrote it in game_player_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_player_activity_changed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* PlayerActivityChanged_descriptor_;   // 0x0000000141F64C90
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerActivityChanged_reflection_;   // 0x0000000141F64CA0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D696D0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D6B220
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = PlayerActivityChanged_descriptor_;
  metadata.reflection = PlayerActivityChanged_reflection_;
  return metadata;
}
