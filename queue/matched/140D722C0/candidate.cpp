// Blizzard::Telemetry::Fenway::Client::SkillPointUsed::Clear, as protoc wrote it in game_skill_point_used.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "game_skill_point_used.pb.h"
#include "google/protobuf/generated_ltcg.h"

// common_skill_state.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::Skill::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    skill_type_ = 0;
    skill_level_ = GOOGLE_LONGLONG(0);
    if (has_skill_name()) {
      if (skill_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        skill_name_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// game_skill_point_used.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::Clear() {
  if (has_updated_skill()) {
    if (updated_skill_ != NULL) updated_skill_->::Blizzard::Telemetry::Fenway::Client::Skill::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000140D722C0
void Blizzard::Telemetry::Fenway::Client::SkillPointUsed::Clear() {
  if (_has_bits_[0 / 32] & 123) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_skill_update_details()) {
      if (skill_update_details_ != NULL) skill_update_details_->::Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::Clear();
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
