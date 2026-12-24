// Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate::Clear, as protoc wrote it in game_quest_reward_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#define IBLIS_LOCAL
#include "game_quest_reward_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

// game_quest_reward_update.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<QuestRewardUpdate_QuestRewardDetails*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 31) {
    ZR_(quest_id_, duration_owned_ms_);
    if (has_quest_name()) {
      if (quest_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        quest_name_->clear();
      }
    }
    if (has_quest_reward()) {
      if (quest_reward_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        quest_reward_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000140D79A20
void Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate::Clear() {
  if (_has_bits_[0 / 32] & 123) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_quest_reward_details()) {
      if (quest_reward_details_ != NULL) quest_reward_details_->::Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::Clear();
    }
    if (has_inventory_state()) {
      if (inventory_state_ != NULL) inventory_state_->::Blizzard::Telemetry::Fenway::Client::InventoryState::Clear();
    }
    if (has_skill_state()) {
      if (skill_state_ != NULL) skill_state_->::Blizzard::Telemetry::Fenway::Client::SkillState::Clear();
    }
    if (has_character_details()) {
      if (character_details_ != NULL) character_details_->::Blizzard::Telemetry::Fenway::Client::CharacterDetails::Clear();
    }
    if (has_game_context()) {
      if (game_context_ != NULL) game_context_->::Blizzard::Telemetry::Fenway::Client::GameContext::Clear();
    }
  }
  stats_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
