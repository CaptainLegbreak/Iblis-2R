// Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::GetMetadata, as protoc wrote it in game_quest_reward_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_quest_reward_update.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* QuestRewardUpdate_QuestRewardDetails_descriptor_;   // 0x0000000141E75B40
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestRewardUpdate_QuestRewardDetails_reflection_;   // 0x0000000141E75B48
void protobuf_AssignDescriptorsOnce();   // 0x0000000140CF42E0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140CF5580
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = QuestRewardUpdate_QuestRewardDetails_descriptor_;
  metadata.reflection = QuestRewardUpdate_QuestRewardDetails_reflection_;
  return metadata;
}
