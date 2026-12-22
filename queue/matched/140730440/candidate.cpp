// Blizzard::Telemetry::Fenway::Client::PlayerDied::Clear, as protoc wrote it in game_player_died.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "game_player_died.pb.h"
#include "google/protobuf/generated_ltcg.h"

// game_player_died.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<PlayerDied_PlayerDeathDetails*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  ZR_(total_gold_lost_, permanent_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000140730440
void Blizzard::Telemetry::Fenway::Client::PlayerDied::Clear() {
  if (_has_bits_[0 / 32] & 251) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_player_death_details()) {
      if (player_death_details_ != NULL) player_death_details_->::Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::Clear();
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
    if (has_attacker_state()) {
      if (attacker_state_ != NULL) attacker_state_->::Blizzard::Telemetry::Fenway::Client::AttackerState::Clear();
    }
  }
  stats_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
