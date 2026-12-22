// Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::~QuestRewardUpdate_QuestRewardDetails, as protoc wrote it in game_quest_reward_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_quest_reward_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::SharedDtor() {
  if (quest_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete quest_name_;
  }
  if (quest_reward_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete quest_reward_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::~QuestRewardUpdate_QuestRewardDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.QuestRewardUpdate.QuestRewardDetails)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::QuestRewardUpdate_QuestRewardDetails() {}

// 0x0000000140D78B60 thunk vdtor:Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails
