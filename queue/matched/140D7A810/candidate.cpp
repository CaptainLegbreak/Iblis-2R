// Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate::MergeFrom, as protoc wrote it in game_quest_reward_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_quest_reward_update.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D7A810
#line 994 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_quest_reward_update.pb.cc"
void Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const QuestRewardUpdate* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const QuestRewardUpdate*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
