// Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate::New, as protoc wrote it in game_quest_reward_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "game_quest_reward_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  quest_reward_details_ = NULL;
  inventory_state_ = NULL;
  skill_state_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate::QuestRewardUpdate()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.QuestRewardUpdate)
}

// 0x0000000140D79990
Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate* Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate::New() const {
  return new QuestRewardUpdate;
}
