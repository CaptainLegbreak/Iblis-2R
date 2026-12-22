// Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::GetMetadata, as protoc wrote it in game_boss_killed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_boss_killed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* BossKilled_BossDetails_descriptor_;   // 0x0000000141EF8320
extern const ::google::protobuf::internal::GeneratedMessageReflection* BossKilled_BossDetails_reflection_;   // 0x0000000141EF8330
void protobuf_AssignDescriptorsOnce();   // 0x000000014072CE50
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014072DCC0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BossKilled_BossDetails_descriptor_;
  metadata.reflection = BossKilled_BossDetails_reflection_;
  return metadata;
}
