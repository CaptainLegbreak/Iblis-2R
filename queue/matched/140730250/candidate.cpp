// Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::GetMetadata, as protoc wrote it in game_player_died.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_player_died.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* PlayerDied_PlayerDeathDetails_descriptor_;   // 0x0000000141EF8358
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerDied_PlayerDeathDetails_reflection_;   // 0x0000000141EF8340
void protobuf_AssignDescriptorsOnce();   // 0x000000014072F4D0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140730250
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = PlayerDied_PlayerDeathDetails_descriptor_;
  metadata.reflection = PlayerDied_PlayerDeathDetails_reflection_;
  return metadata;
}
