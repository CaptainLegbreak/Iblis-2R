// Blizzard::Telemetry::Fenway::Client::BossKilled::Clear, as protoc wrote it in game_boss_killed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "game_boss_killed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// game_boss_killed.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    fight_duration_ms_ = GOOGLE_ULONGLONG(0);
    if (has_boss_name()) {
      if (boss_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        boss_name_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x000000014072DE90
void Blizzard::Telemetry::Fenway::Client::BossKilled::Clear() {
  if (_has_bits_[0 / 32] & 125) {
    if (has_act_session_details()) {
      if (act_session_details_ != NULL) act_session_details_->::Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::Clear();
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
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
  }
  stats_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
