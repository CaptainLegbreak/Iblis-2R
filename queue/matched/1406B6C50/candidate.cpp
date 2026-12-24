// Blizzard::Telemetry::Fenway::Client::ActUpdated::Clear, as protoc wrote it in game_act_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "game_act_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// game_act_updated.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<ActUpdated_ActSessionDetails*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  ZR_(session_duration_ms_, completed_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x00000001406B6C50
void Blizzard::Telemetry::Fenway::Client::ActUpdated::Clear() {
  if (_has_bits_[0 / 32] & 123) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_act_session_details()) {
      if (act_session_details_ != NULL) act_session_details_->::Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::Clear();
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
