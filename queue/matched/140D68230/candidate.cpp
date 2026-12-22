// Blizzard::Telemetry::Fenway::Client::CompletedRespec::Clear, as protoc wrote it in game_completed_respec.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "game_completed_respec.pb.h"
#include "google/protobuf/generated_ltcg.h"

// game_completed_respec.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::Clear() {
  if (has_respec_method()) {
    if (respec_method_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
      respec_method_->clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000140D68230
void Blizzard::Telemetry::Fenway::Client::CompletedRespec::Clear() {
  if (_has_bits_[0 / 32] & 119) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_respec_details()) {
      if (respec_details_ != NULL) respec_details_->::Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::Clear();
    }
    if (has_character_details()) {
      if (character_details_ != NULL) character_details_->::Blizzard::Telemetry::Fenway::Client::CharacterDetails::Clear();
    }
    if (has_inventory_state()) {
      if (inventory_state_ != NULL) inventory_state_->::Blizzard::Telemetry::Fenway::Client::InventoryState::Clear();
    }
    if (has_skill_state()) {
      if (skill_state_ != NULL) skill_state_->::Blizzard::Telemetry::Fenway::Client::SkillState::Clear();
    }
    if (has_game_context()) {
      if (game_context_ != NULL) game_context_->::Blizzard::Telemetry::Fenway::Client::GameContext::Clear();
    }
  }
  stats_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
