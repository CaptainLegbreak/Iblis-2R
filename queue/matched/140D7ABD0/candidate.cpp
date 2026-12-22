// Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate::GetMetadata, as protoc wrote it in game_quest_reward_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_quest_reward_update.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* QuestRewardUpdate_descriptor_;   // 0x0000000141F64DC0
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestRewardUpdate_reflection_;   // 0x0000000141F64DD0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D785B0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D7ABD0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = QuestRewardUpdate_descriptor_;
  metadata.reflection = QuestRewardUpdate_reflection_;
  return metadata;
}
